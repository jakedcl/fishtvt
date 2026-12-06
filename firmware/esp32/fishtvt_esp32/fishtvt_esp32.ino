// fishtvt ESP32-S3 firmware for the OpenEcho TUSS4470 shield v002.
// Port of Neumi/open_echo TUSS4470_arduino (Uno). Same 0xAA frame over
// USB serial at 250000 baud, plus Wi-Fi UDP and a phone page.
// See ../README.md before wiring anything.

#include "settings.h"
#include <SPI.h>
#include "esp_adc/adc_continuous.h"

#if WIFI_ENABLED
#include <WiFi.h>
#include <WebServer.h>
#include "lwip/sockets.h"
#endif

// ---------------- Frame (identical to the Uno firmware) ----------------
struct __attribute__((packed)) Frame {
  uint8_t start = 0xAA;
  uint16_t depth_index;
  int16_t temp_scaled;
  uint16_t vDrv_scaled;
  uint8_t samples[NUM_SAMPLES];
  uint8_t checksum;
};
static Frame frame;
static uint8_t usbTxFrame[1 + 2 + 2 + 2 + NUM_SAMPLES + 1];
static const size_t FRAME_LEN = sizeof(usbTxFrame);
static_assert(sizeof(Frame) == FRAME_LEN, "frame must match the Uno layout");

static uint16_t depthIndex = 0;
static float samplePeriodUs = 1e6f / ADC_SAMPLE_FREQ_HZ;  // replaced by boot measurement
static bool selfTestPassed = false;
static uint32_t pingCount = 0;

// ---------------- ADC (DMA continuous) ----------------
static adc_continuous_handle_t adcHandle = nullptr;
static const uint32_t ADC_FRAME_BYTES = 256;  // 64 results per read
static const uint32_t ADC_RESULTS_PER_READ = ADC_FRAME_BYTES / SOC_ADC_DIGI_RESULT_BYTES;
static uint8_t adcRaw[ADC_FRAME_BYTES];
static adc_continuous_data_t adcParsed[ADC_RESULTS_PER_READ];

// ---------------- Burst (RMT) ----------------
static rmt_data_t burst[BURST_CYCLES];

// ---------------- TUSS4470 SPI (same helpers as upstream) ----------------
static uint8_t misoBuf[2];

static uint8_t parity16(uint16_t val) {
  uint8_t ones = 0;
  for (uint8_t i = 0; i < 16; i++) ones += (val >> i) & 1;
  return (ones + 1) % 2;  // odd parity
}

static void spiTransfer(uint8_t *mosi) {
  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE1));
  digitalWrite(PIN_NCS, LOW);
  misoBuf[0] = SPI.transfer(mosi[0]);
  misoBuf[1] = SPI.transfer(mosi[1]);
  digitalWrite(PIN_NCS, HIGH);
  SPI.endTransaction();
}

static uint8_t tussRead(uint8_t addr) {
  uint8_t b[2] = {(uint8_t)(0x80 + ((addr & 0x3F) << 1)), 0x00};
  b[0] |= parity16((b[0] << 8) | b[1]);
  spiTransfer(b);
  return misoBuf[1];
}

static void tussWrite(uint8_t addr, uint8_t data) {
  uint8_t b[2] = {(uint8_t)((addr & 0x3F) << 1), data};
  b[0] |= parity16((b[0] << 8) | b[1]);
  spiTransfer(b);
}

struct RegCfg { uint8_t addr; uint8_t value; const char *name; };
static const RegCfg REGS[] = {
  {0x10, FILTER_FREQUENCY_REGISTER, "BPF_CONFIG_1 (filter)"},
  {0x16, 0x0F, "VDRV_CTRL"},
  {0x1A, 0x0F, "BURST_PULSE"},
  {0x17, THRESHOLD_VALUE, "ECHO_INT_CONFIG (threshold)"},
  {0x13, LNA_GAIN_REGISTER, "DEV_CTRL_2 (LNA gain)"},
};
static const int NUM_REGS = sizeof(REGS) / sizeof(REGS[0]);

static void tussConfigure() {
  for (int i = 0; i < NUM_REGS; i++) tussWrite(REGS[i].addr, REGS[i].value);
}

static void setLed(uint8_t r, uint8_t g, uint8_t b) { rgbLedWrite(PIN_RGB_LED, r, g, b); }

// Writes the config, reads every register back, prints PASS/FAIL as text.
static bool runSelfTest() {
  tussConfigure();
  Serial.println();
  Serial.println("=== fishtvt ESP32 self-test (TUSS4470 SPI) ===");
  bool ok = true;
  int allZero = 0, allFF = 0;
  for (int i = 0; i < NUM_REGS; i++) {
    uint8_t got = tussRead(REGS[i].addr);
    bool match = (got == REGS[i].value);
    if (got == 0x00) allZero++;
    if (got == 0xFF) allFF++;
    ok &= match;
    Serial.printf("  reg 0x%02X %-28s wrote 0x%02X read 0x%02X  %s\n", REGS[i].addr, REGS[i].name,
                  REGS[i].value, got, match ? "ok" : "MISMATCH");
  }
  if (allZero == NUM_REGS) Serial.println("  hint: every read is 0x00 -> check SDO (GPIO13), 3V3->shield 5V pin, GND");
  if (allFF == NUM_REGS) Serial.println("  hint: every read is 0xFF -> check NCS (GPIO10), SCLK (GPIO12), SDI (GPIO11)");
  Serial.println(ok ? "SELFTEST PASS" : "SELFTEST FAIL");
  setLed(ok ? 0 : 40, ok ? 40 : 0, 0);  // green pass, red fail
  return ok;
}

// ---------------- ADC helpers ----------------
static bool adcSetup() {
  adc_unit_t unit;
  adc_channel_t channel;
  if (adc_continuous_io_to_channel(PIN_VOUT, &unit, &channel) != ESP_OK || unit != ADC_UNIT_1) return false;

  adc_continuous_handle_cfg_t hcfg = {};
  hcfg.max_store_buf_size = 16384;  // ~4096 samples
  hcfg.conv_frame_size = ADC_FRAME_BYTES;
  if (adc_continuous_new_handle(&hcfg, &adcHandle) != ESP_OK) return false;

  static adc_digi_pattern_config_t pattern = {};
  pattern.atten = ADC_ATTEN_DB_12;  // ~0-3.1 V
  pattern.channel = channel;
  pattern.unit = unit;
  pattern.bit_width = ADC_BITWIDTH_12;

  adc_continuous_config_t cfg = {};
  cfg.pattern_num = 1;
  cfg.adc_pattern = &pattern;
  cfg.sample_freq_hz = ADC_SAMPLE_FREQ_HZ;
  cfg.conv_mode = ADC_CONV_SINGLE_UNIT_1;
  return adc_continuous_config(adcHandle, &cfg) == ESP_OK;
}

// Reads up to `want` 8-bit samples into dst (if non-null). Returns count read.
static uint32_t adcCollect(uint8_t *dst, uint32_t want, uint32_t skip) {
  uint32_t got = 0, skipped = 0;
  while (got < want) {
    uint32_t len = 0;
    if (adc_continuous_read(adcHandle, adcRaw, ADC_FRAME_BYTES, &len, 100) != ESP_OK) break;
    uint32_t n = 0;
    if (adc_continuous_parse_data(adcHandle, adcRaw, len, adcParsed, &n) != ESP_OK) continue;
    for (uint32_t i = 0; i < n && got < want; i++) {
      if (!adcParsed[i].valid) continue;
      if (skipped < skip) { skipped++; continue; }
      if (dst) dst[got] = (uint8_t)(adcParsed[i].raw_data >> 4);  // 12 bit -> 8 bit
      got++;
    }
  }
  return got;
}

// Measures the real ADC sample rate over ~8000 samples.
static void measureSampleRate() {
  adc_continuous_start(adcHandle);
  adcCollect(nullptr, ADC_RESULTS_PER_READ, 0);  // let it settle
  uint32_t t0 = micros();
  uint32_t n = adcCollect(nullptr, 8000, 0);
  uint32_t dt = micros() - t0;
  adc_continuous_stop(adcHandle);
  adc_continuous_flush_pool(adcHandle);
  if (n > 0 && dt > 0) samplePeriodUs = (float)dt / n;
  Serial.printf("ADC: asked %d Hz, measured %.0f Hz (%.2f us/sample; viewer assumes 13.20)\n",
                ADC_SAMPLE_FREQ_HZ, 1e6f / samplePeriodUs, samplePeriodUs);
  if (fabsf(samplePeriodUs - 13.2f) > 0.4f)
    Serial.println("ADC WARNING: rate differs from 13.2 us; viewer depth scale will be off by that ratio");
}

// ---------------- One ping ----------------
static void ping() {
  adc_continuous_start(adcHandle);
  uint32_t tAdc = micros();
  tussWrite(0x1B, 0x01);  // TOF trigger; burst must follow within 64 us
  uint32_t tBurst = micros();
  rmtWriteAsync(PIN_IO2, burst, BURST_CYCLES);
  // Drop the samples taken between ADC start and the burst so sample 0 ~ burst start.
  uint32_t skip = (uint32_t)((tBurst - tAdc) / samplePeriodUs + 0.5f);
  uint32_t got = adcCollect(frame.samples, NUM_SAMPLES, skip);
  tussWrite(0x1B, 0x00);
  adc_continuous_stop(adcHandle);
  adc_continuous_flush_pool(adcHandle);
  for (uint32_t i = got; i < NUM_SAMPLES; i++) frame.samples[i] = 0;

#if USE_DEPTH_OVERRIDE
  uint8_t best = 0;
  uint16_t bestIdx = 0;
  for (int i = BLINDZONE_SAMPLE_END; i < NUM_SAMPLES; i++) {
    if (frame.samples[i] > best) { best = frame.samples[i]; bestIdx = i; }
  }
  depthIndex = bestIdx;
#endif
  pingCount++;
}

static void buildFrame() {
  frame.depth_index = depthIndex;
  frame.temp_scaled = 0;  // no temperature sensor yet
  frame.vDrv_scaled = 0;  // no VDRV sense yet
  uint8_t cs = 0;
  cs ^= frame.depth_index & 0xFF; cs ^= frame.depth_index >> 8;
  cs ^= frame.temp_scaled & 0xFF; cs ^= (uint16_t)frame.temp_scaled >> 8;
  cs ^= frame.vDrv_scaled & 0xFF; cs ^= frame.vDrv_scaled >> 8;
  for (int i = 0; i < NUM_SAMPLES; i++) cs ^= frame.samples[i];
  frame.checksum = cs;
}

static float indexToMeters(uint16_t idx) { return idx * samplePeriodUs * 1e-6f * SOUND_SPEED_MPS / 2.0f; }

// ---------------- Wi-Fi ----------------
#if WIFI_ENABLED
static WebServer server(80);
static int udpSock = -1;
static const int PHONE_TRACE_POINTS = 360;
static char phoneDataJson[2400];

static char *appendU8(char *p, const char *end, uint8_t v) {
  if (p + 3 >= end) return p;
  if (v >= 100) *p++ = (char)('0' + (v / 100));
  if (v >= 10) *p++ = (char)('0' + ((v / 10) % 10));
  *p++ = (char)('0' + (v % 10));
  return p;
}

static void updatePhoneJson() {
  const int step = NUM_SAMPLES / PHONE_TRACE_POINTS;
  char *p = phoneDataJson;
  const char *end = phoneDataJson + sizeof(phoneDataJson) - 2;
  int n = snprintf(p, (size_t)(end - p),
                   "{\"depth_m\":%.3f,\"depth_index\":%u,\"ping\":%lu,\"us\":%.3f,\"n\":%d,\"blind\":%d,"
                   "\"max_m\":%.2f,\"trace\":[",
                   indexToMeters(depthIndex), (unsigned)depthIndex, (unsigned long)pingCount, samplePeriodUs,
                   NUM_SAMPLES, BLINDZONE_SAMPLE_END, indexToMeters(NUM_SAMPLES));
  if (n < 0) return;
  p += n;
  if (p >= end) return;
  for (int pt = 0; pt < PHONE_TRACE_POINTS; pt++) {
    uint8_t m = 0;
    for (int i = pt * step; i < (pt + 1) * step; i++)
      if (frame.samples[i] > m) m = frame.samples[i];
    if (pt) *p++ = ',';
    p = appendU8(p, end, m);
    if (p >= end) return;
  }
  if (p + 2 < end) {
    *p++ = ']';
    *p++ = '}';
    *p = '\0';
  }
}

static const char PAGE[] PROGMEM = R"HTML(<!DOCTYPE html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no">
<title>fishtvt</title>
<style>
*{box-sizing:border-box}body{margin:0;font-family:system-ui,-apple-system,sans-serif;background:#050a10;color:#dde8ef}
.hdr{text-align:center;padding:10px 12px 6px;background:#0a1520;border-bottom:1px solid #1a3040}
#d{font-size:clamp(2.8rem,12vw,4.2rem);font-weight:700;letter-spacing:-.02em;line-height:1.05;color:#7ee8d6}
#s{font-size:.78rem;color:#6a8fa3;margin-top:4px}
.chart-wrap{padding:8px 6px 4px}
canvas{display:block;width:100%;height:auto;border-radius:6px;background:#030810;touch-action:none}
.ctrl{display:flex;flex-wrap:wrap;gap:10px 14px;align-items:center;justify-content:center;padding:10px 12px 16px;font-size:.85rem}
.ctrl label{display:flex;align-items:center;gap:8px;color:#8fb3c7}
.ctrl input[type=range]{width:120px;accent-color:#4fd1c5}
.ctrl select{background:#0f1f2a;color:#e8f1f5;border:1px solid #2a4555;border-radius:6px;padding:6px 8px}
.ctrl button{background:#1a3344;color:#e8f1f5;border:1px solid #3a6070;border-radius:8px;padding:8px 16px;font-size:.9rem}
.ctrl button.on{background:#3d2a10;border-color:#d69e2e;color:#fbd38d}
</style></head><body>
<header class="hdr"><div id="d">--</div><div id="s">waiting for sonar…</div></header>
<div class="chart-wrap"><canvas id="c" width="320" height="360"></canvas></div>
<div class="ctrl">
<label>Gain <input type="range" id="gain" min="32" max="480" value="168"></label>
<label>Range <select id="range"><option value="3">3 m</option><option value="5" selected>5 m</option><option value="10">10 m</option><option value="15">15 m</option><option value="17">Full</option></select></label>
<button type="button" id="pause">Pause</button>
</div>
<script>
(function(){
const SOUND=1440,LW=44,INTERVAL=65;
const cv=document.getElementById('c'),g=cv.getContext('2d'),gainEl=document.getElementById('gain'),rangeEl=document.getElementById('range'),pauseEl=document.getElementById('pause');
let cols=null,cw=0,ch=0,img=null,last=null,paused=false,fc=0,fpsT=0,fps=0;
function maxDepthM(){const v=+rangeEl.value;return v>=17?(last?last.max_m:17):v;}
function maxSample(n,us,zM){return Math.min(n-1,zM*2/(us*1e-6*SOUND));}
function sampleForY(y,H,n,us,zM){const ms=maxSample(n,us,zM);return H<2?0:(y/(H-1))*ms;}
function ampAt(s,n,t){if(!t||!t.length||n<2)return 0;const f=s/(n-1)*(t.length-1),i=Math.floor(f),r=f-i;return t[i]*(1-r)+t[Math.min(i+1,t.length-1)]*r;}
function sonarColor(a){
 a=Math.min(255,Math.max(0,a))|0;if(a<8)return[4,8,14];if(a<40)return[8,18,36];
 if(a<90)return[10,48,72];if(a<140)return[20,110,95];if(a<190)return[180,200,60];
 if(a<230)return[240,140,40];return[255,240,200];
}
function layout(){
 const dpr=Math.min(window.devicePixelRatio||1,2),full=Math.floor((cv.parentElement.clientWidth||320)*dpr);
 const h=Math.floor(Math.min(400,Math.max(260,window.innerHeight*.52))*dpr),w=Math.max(80,full-LW);
 if(w===cw&&h===ch&&cols){cv.width=w+LW;cv.height=h;return;}
 cw=w;ch=h;cv.width=w+LW;cv.height=h;cols=new Uint8Array(w*h);img=g.createImageData(w,h);
}
function pushColumn(j){
 layout();const H=ch,W=cw,zM=maxDepthM(),gn=+gainEl.value/128,ms=maxSample(j.n,j.us,zM);
 cols.copyWithin(0,H,W*H);
 for(let y=0;y<H;y++){
  let a=ampAt(sampleForY(y,H,j.n,j.us,zM),j.n,j.trace)*gn;if(a>255)a=255;
  cols[(W-1)*H+y]=a|0;
 }
 last=j;
}
function draw(){
 layout();if(!cols||!last){g.fillStyle='#030810';g.fillRect(0,0,cv.width,cv.height);return;}
 const H=ch,W=cw,zM=maxDepthM(),px=img.data,j=last,ms=maxSample(j.n,j.us,zM);
 for(let y=0;y<H;y++)for(let x=0;x<W;x++){
  const a=cols[x*H+y],[r,gc,b]=sonarColor(a),i=(y*W+x)*4;px[i]=r;px[i+1]=gc;px[i+2]=b;px[i+3]=255;
 }
 g.fillStyle='#030810';g.fillRect(0,0,cw+LW,ch);g.putImageData(img,LW,0);
 const blindEnd=Math.min(H,(Math.min(j.blind,ms)/ms)*H);
 g.fillStyle='rgba(28,36,46,.88)';g.fillRect(LW,0,W,blindEnd);
 g.strokeStyle='rgba(90,120,140,.45)';g.lineWidth=1;g.beginPath();
 const step=zM<=5?1:zM<=10?2:5;
 for(let m=0;m<=zM;m+=step){const sy=Math.min(H-1,m/zM*(H-1));g.moveTo(LW,sy);g.lineTo(LW+W,sy);}
 g.stroke();
 g.fillStyle='rgba(140,170,190,.9)';g.font=(Math.max(10,Math.round(11*(window.devicePixelRatio||1)))+'px system-ui');
 g.textAlign='right';g.textBaseline='middle';
 for(let m=0;m<=zM;m+=step){const sy=Math.min(H-1,m/zM*(H-1));g.fillText(m+'m',LW-4,sy);}
 const dy=Math.min(H-1,j.depth_m/zM*(H-1));
 g.strokeStyle='rgba(246,173,85,.95)';g.lineWidth=2;g.beginPath();g.moveTo(LW,dy);g.lineTo(LW+W,dy);g.stroke();
}
let inflight=false;
async function tick(){
 if(!paused&&!inflight){inflight=true;try{
  const r=await fetch('/data',{cache:'no-store'});const j=await r.json();
  document.getElementById('d').textContent=j.depth_m.toFixed(2)+' m';
  fc++;const now=performance.now();if(now-fpsT>999){fps=fc;fc=0;fpsT=now;}
  document.getElementById('s').textContent='ping '+j.ping+' · '+j.us.toFixed(2)+' µs/sample (measured) · '+fps+' col/s';
  pushColumn(j);
 }catch(e){document.getElementById('s').textContent='no data — check Wi‑Fi';}finally{inflight=false;}}
 draw();setTimeout(tick,INTERVAL);
}
pauseEl.onclick=()=>{paused=!paused;pauseEl.classList.toggle('on',paused);pauseEl.textContent=paused?'Resume':'Pause';};
rangeEl.onchange=()=>{if(cols)cols.fill(0);draw();};
window.onresize=()=>{cols=null;draw();};
tick();
})();
</script></body></html>)HTML";

static void handleRoot() { server.send_P(200, "text/html", PAGE); }

static void handleData() {
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", phoneDataJson);
}

static void wifiSetup() {
  WiFi.mode(WIFI_AP);
  WiFi.setSleep(WIFI_PS_NONE);
  bool ok = WiFi.softAP(WIFI_SSID, WIFI_PASS);
  Serial.printf("Wi-Fi AP %s: ssid=%s pass=%s page=http://%s\n", ok ? "OK" : "FAILED", WIFI_SSID, WIFI_PASS,
                WiFi.softAPIP().toString().c_str());
  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();
  phoneDataJson[0] = '\0';
  udpSock = lwip_socket(AF_INET, SOCK_DGRAM, 0);
  int yes = 1;
  if (udpSock >= 0) lwip_setsockopt(udpSock, SOL_SOCKET, SO_BROADCAST, &yes, sizeof(yes));
}

static void udpSend(uint16_t port) {
  if (udpSock < 0) return;
  struct sockaddr_in to = {};
  to.sin_family = AF_INET;
  to.sin_port = htons(port);
  IPAddress ip = WiFi.softAPIP();
  to.sin_addr.s_addr = (uint32_t)IPAddress(ip[0], ip[1], ip[2], 255);
  lwip_sendto(udpSock, &frame, FRAME_LEN, 0, (struct sockaddr *)&to, sizeof(to));
}
#endif

// ---------------- Arduino entry points ----------------
void setup() {
  Serial.setTxBufferSize(8192);
  Serial.begin(SERIAL_BAUD);
  delay(300);
  Serial.println();
  Serial.println("fishtvt ESP32-S3 OpenEcho firmware");

  pinMode(PIN_NCS, OUTPUT);
  digitalWrite(PIN_NCS, HIGH);
  pinMode(PIN_IO1, OUTPUT);
  digitalWrite(PIN_IO1, HIGH);
  pinMode(PIN_OUT4, INPUT_PULLUP);
  SPI.begin(PIN_SCLK, PIN_MISO, PIN_MOSI, -1);

  // 16 cycles of 200 kHz at 10 MHz RMT resolution = 25 ticks high + 25 low.
  const uint16_t half = 10000000UL / DRIVE_FREQUENCY / 2;
  for (int i = 0; i < BURST_CYCLES; i++) burst[i] = {half, 1, half, 0};
  if (!rmtInit(PIN_IO2, RMT_TX_MODE, RMT_MEM_NUM_BLOCKS_1, 10000000)) Serial.println("RMT init FAILED");
  rmtSetEOT(PIN_IO2, 0);

  selfTestPassed = runSelfTest();

  if (!adcSetup()) Serial.println("ADC init FAILED");
  else measureSampleRate();
  Serial.printf("Depth scale: %.4f m per sample at %.0f m/s; max range %.1f m\n",
                indexToMeters(1), SOUND_SPEED_MPS, indexToMeters(NUM_SAMPLES));

#if WIFI_ENABLED
  wifiSetup();
#endif

#if SELFTEST_ONLY
  Serial.println("SELFTEST_ONLY=1: not streaming. Re-running self-test every 2 s.");
#else
  if (selfTestPassed || STREAM_EVEN_IF_SELFTEST_FAILS) {
    Serial.println("Streaming binary sonar frames in 1 s (the monitor will show gibberish; that is normal).");
    delay(1000);
  } else {
    Serial.println("Not streaming because the self-test failed. Fix wiring, then press RST.");
  }
#endif
}

void loop() {
#if SELFTEST_ONLY
  delay(2000);
  selfTestPassed = runSelfTest();
#if WIFI_ENABLED
  server.handleClient();
#endif
  return;
#else
  if (!selfTestPassed && !STREAM_EVEN_IF_SELFTEST_FAILS) {
    static uint32_t last = 0;
    if (millis() - last > 2000) { last = millis(); Serial.println("SELFTEST FAIL (not streaming)"); }
#if WIFI_ENABLED
    server.handleClient();
#endif
    delay(5);
    return;
  }

#if WIFI_ENABLED
  const bool phoneOn = WiFi.softAPgetStationNum() > 0;
  if (phoneOn) {
    for (int i = 0; i < 4; i++) server.handleClient();
    delay(1);
  }
#endif
  ping();
  buildFrame();
  memcpy(usbTxFrame, &frame, FRAME_LEN);
  Serial.write(usbTxFrame, FRAME_LEN);
  Serial.flush();
#if WIFI_ENABLED
  if (phoneOn) {
    updatePhoneJson();
    udpSend(UDP_PORT_DESKTOP);
    udpSend(UDP_PORT_WEB);
    for (int i = 0; i < 8; i++) server.handleClient();
  } else {
    server.handleClient();
  }
#endif
#if WIFI_ENABLED
  delay(phoneOn ? 3 : 10);
#else
  delay(10);
#endif
#endif
}
