> This file is the technical build plan researched on 2026-11-18 (America/New_York). It is part of the fishtvt knowledge base. Start at [../README.md](../README.md) for project context, the bill of materials, the decision log, and open questions.

# fishtvt build plan: sonar fishing bobber (OpenEcho TUSS4470 + ESP32-S3)

Researched 2026-11-18 (America/New_York). Sources: Neumi/open_echo repo at commit `0c4e6e7` (2026-10-05), TI TUSS4470 datasheet SLDS251A, Espressif ESP-IDF/ESP32-S3 docs, Alibaba transducer listing, Adafruit/Pololu/DigiKey product pages, Aerosemi MT3608 datasheet.
Labels: **[repo]** = read from the open_echo repo; **[DS]** = from a datasheet or product page; **[calc]** = my own arithmetic; **[est]** = estimate, verify on the bench; **[unverified]** = could not confirm.

---

## 0. The findings that change the plan

1. **No level shifter is needed for the ESP32-S3.** On the v002 board, the TUSS4470's `VDD` (pin 10) is wired only to the shield's **5V** header pin [repo: kicad_pcb netlist]. TUSS4470 VDD accepts 3.1–5.5 V, and its logic thresholds and `VOUT` scale follow VDD [DS]. So on the ESP32, feed the shield's **"5V" pin with the ESP32's 3.3 V**. Then every IO is 3.3 V logic, and `VOUT` stays in the 3.3 V range (the firmware already selects `VOUT_SCALE_SEL=0`, "map output to 3.3 V"). Do **not** run the shield at 5 V into an ESP32. At VDD=5 V, VIH(min) is 3.5 V (ESP32 outputs only 3.3 V), and SDO/OUT3/OUT4 swing to 5 V, which is over the ESP32's limit.
2. **There's no ESP32 port, but a 3.3 V WiFi port exists to copy.** The repo has a **Raspberry Pi Pico W** port (`development/PICOW2040_TUSS4470/`) and an **Arduino UNO R4 WiFi** port. Both stream the same `0xAA` binary frame over **UDP** straight into Neumi's desktop app [repo]. The only ESP32 project I found (matztam/open_echo_cyd_display) is a *display* fed by an RP2040 over UART, not a driver port. Plan: write a port that emits the identical frame, so the existing desktop and web viewers work on day one.
3. **The ESP32-S3 ADC is fast enough, about the same as the Uno.** ESP-IDF caps S3 continuous (DMA) ADC at **83,333 S/s** (`SOC_ADC_SAMPLE_FREQ_THRES_HIGH`). That's 12 µs/sample, about 0.86 cm/sample in water, versus the Uno's 13.2 µs [DS + calc]. TUSS4470 outputs an *envelope*, so this rate is plenty. With 8 MB PSRAM you can capture 30 m+ (about 3,500 samples). Use **ADC1** only (ADC2 conflicts with WiFi).
4. **The default firmware ignores the first ~4.3 m of water** for depth detection (`BLINDZONE_SAMPLE_END 450` × 13.2 µs × 1440/2) [repo + calc], and it defaults to **40 kHz**. For a lake bobber, set 200 kHz and drop the blind zone to about 80–100 samples (0.8–0.95 m), then tune.
5. **The boost converter is not a power problem.** The TUSS4470 refills its VDRV capacitor through an internal **10 or 20 mA current source** [DS], and a 16-cycle burst uses about 50 µJ [calc/est]. So the 20 V rail averages around a milliamp. **WiFi (≈355 mA TX peaks, ≈95 mA RX baseline) dominates the budget** [DS].
6. **Power chain swap: use a Pololu S7V8F3 (3.3 V, SHDN pin, <0.1 mA quiescent) instead of the S13V10F5 (5 V, no enable, 10–20 mA quiescent).** Going battery → 5 V → the dev board's 3.3 V LDO throws away about a third of the energy. Estimated runtime on the 1200 mAh LiPo: **~4.5 h with the planned chain vs ~7 h with the 3.3 V buck-boost** [calc/est]. The SHDN pin also gives you a sealed **magnet (reed-switch) on/off**.
7. **Two "gotchas" on the bench:**
   - On Python **3.12+**, Neumi's desktop app crashes at startup. `pyqtdarktheme` 2.x requires Python <3.12, pip silently installs 0.1.7, and that version has no `setup_theme()` [verified with pip]. **Use Python 3.11.**
   - The transducer terminal labelled "GND" is really the H-bridge's **OUTB**, which swings to VDRV during each ping. The bridge drives ±VDRV, so about 40 Vpp at 20 V [DS + schematic]. **Never tie the transducer's "GND"/shield lead to circuit ground or a metal chassis.**
8. **Field realities to plan around:**
   - WiFi from an antenna ~5 cm above the water is short-range. My two-ray estimate is ~40 m to a phone held at 1.5 m, and ~75 m if the antenna sits 15 cm up [calc/est].
   - The 14° beam only sees a circle about **0.25 × depth** wide (1.2 m at 5 m).
   - A *stationary* bobber shows fish as streaks or blips, not the classic "arches." Arches come from a moving boat.
   - The planned ATTEND magnetic connectors showed **0 in stock / 12-week lead time** on DigiKey today.

---

## 1. What you have (verified against the repo)

**Board: OpenEcho TUSS4470 Arduino shield, almost certainly v002** (README points JLCPCB orders to `TUSS4470_shield_002/TUSS4470_shield_hardware`). Check that the silkscreen says **"version 002 / ver: 002 2025-05-02."** If it says 003, stop and tell me: v003 has its own boost converter (LM2733) and a 3-pin transducer terminal, and some of this plan changes.

Shield pin map (Uno pin → TUSS4470) [repo: `shield_pinout.png`, netlist]:

| Uno pin | Shield net | TUSS4470 pin | Purpose |
|---|---|---|---|
| D13 | SCLK | 4 | SPI clock |
| D12 | SDO (MISO) | 6 | SPI data out of TUSS |
| D11 | SDI (MOSI) | 5 | SPI data into TUSS |
| D10 | NCS | 3 | SPI chip select |
| D9 | IO_2 | 8 | burst clock (MCU generates the 200 kHz square wave) |
| D8 | IO_1 | 7 | held HIGH (IO_MODE 0) |
| D2 | OUT_4 | 19 | threshold/echo interrupt |
| D3 | OUT_3 | 1 | general output (unused by firmware) |
| A0 | VOUT | 9 | analog echo envelope (0–3.3 V scale) |
| 5V | +5V | 10 (VDD) | TUSS logic/analog supply (only other loads: 10 nF cap + PWR LED) |
| VIN | Arduino VIN | → J4 | one VDRV source option |

Other parts on the board [repo BOM/netlist]:
- **J4 "Vdrv / VCC SELECT"**: a 3-pin header `XT30 | VDRV | VIN`. The jumper on XT30–VDRV powers the drive from the XT30. The jumper on VDRV–VIN powers it from the Uno's VIN (barrel jack). The middle pin feeds D1 (1N4001) → R1 (10 Ω) → TUSS `VPWR`. So effective VPWR is the source voltage minus about 0.7–1 V.
- **J1 XT30 (male, PCB)**: input 5–28 V. Pin 2 = +. There's no reverse-polarity protection before the LED, but D1 protects the chip.
- **cFLT jumpers** (top group: 40k / 200k / CUSTOM = 15 nF / 3.2 nF / 1 nF) and **cINN jumpers** (bottom group: CUSTOM / 40k / 200k = 8.2 nF / 106 nF / 21.2 nF). These values match TI's formulas (CINN = 1/(2π·150·f/4) → 21.2 nF @200 kHz; CFLT ≈ 3.2 nF @200 kHz) [DS + calc].
- **J2 transducer terminal** (3.5 mm, 2-pin): pin 1 = SIG (OUTA + INP via 200 Ω/330 pF), pin 2 = "GND" (actually OUTB). J8 is a 2.54 mm 2-pin header in parallel.
- LEDs: `LED_PWR` (5V rail), `LED_VIN`, `LED_XT30`.
- **What JLCPCB placed:** the CPL includes the through-hole J1 (XT30), J4, and JP1–JP6 headers *if you selected them*. The Uno headers (J3/J5/J6/J7) and J2 are **not in the BOM**, so you solder those. Look at your boards to see which you got.

**Transducer: Wuxi Lianhui LH-SS200-02A** [DS: Alibaba listing]
- 200 kHz ±4 kHz, PZT-4, beam 14° ±1°, capacitance 1500 pF ±15%, shunt impedance 500 Ω ±30%, transmit response 161 dB, receive −190 dB, −20 to 70 °C, ABS housing.
- Neumi's table rates it ⭐⭐⭐ "Cheap Bathymetry," with range **~2 m in air / >30 m in water** at 20 V VDRV. So "doesn't work in air under 2 m" in the doc is a misread: it *reaches* about 2 m in air. Short air tests (ceiling at ~1–1.5 m) are a valid smoke test.
- Unknown [unverified]: dimensions, weight, cable type, and which lead is which. Measure and weigh it, and check whether the cable has a braid/shield.

**ESP32-S3 boards: Hosyond N16R8** (16 MB flash, **8 MB octal PSRAM**) [DS: Amazon listing]. Octal PSRAM means **GPIO35–37 are unavailable**.

---

## 2. Phase A: solder and assemble the main shield (for the Uno)

**What goes where**
1. **Uno stacking headers**: 1×10 on the D8–D13/GND/AREF/SDA/SCL row, 1×8 on D0–D7, 1×8 on the power row (uREF…VIN), 1×6 on A0–A5. Stacking (long-leg female) headers let you plug jumper wires into the top later for the ESP32.
2. **3.5 mm 2-pin screw terminal → J2 "transducer"**: wire openings face the board edge.
3. **XT30**: if J1 is unpopulated, solder an XT30 **pigtail's wires straight into the J1 holes** (red → "+" hole, black → "−"; confirm with continuity). Otherwise you'll plug the pigtail's mating connector into J1.
4. **Jumper caps for 200 kHz**: exactly **two caps**, one on **cFLT "200kHz"** (JP3) and one on **cINN "200kHz"** (JP4). Nothing on the 40k or CUSTOM pairs. (150 kHz would be 200k + CUSTOM on both [repo README].) If the JP headers weren't populated, solder 1×2 male headers.
5. **J4 Vdrv selector**: one cap. **VDRV–VIN** for Phase B1 (12 V barrel), **XT30–VDRV** for Phase B2 (MT3608). **Never both.** And if you ever do Neumi's direct-wire MT3608 mod to the VDRV middle pin, **remove the J4 cap**. Otherwise 20 V back-feeds the Uno's VIN.

**Beginner soldering checklist (YIHUA 926 III, lead-free solder)**
- Set the iron to **~350 °C** for lead-free (raise it to 370–380 °C for the thick 16 AWG XT30 wires). Use a chisel/bevel tip, wet the sponge or use brass wool, and re-tin the tip often.
- Use **flux** (a pen is ~$6–8 and makes everything easier), ventilation, safety glasses, and wash your hands after.
- Header alignment trick: push the headers through the shield, **plug the shield onto the unpowered Uno**, and solder one pin per header. Check it's straight, then do the rest.
- A good joint is a shiny, concave "volcano" that wets both the pad and the pin. Heat pad and pin together for 2–3 s, feed solder into the joint (not the iron), remove solder, then remove the iron.
- Check every adjacent pin pair for **bridges** with a phone camera at 2–3× zoom. Clear one with flux + a clean tip, or solder wick.
- Practice on a scrap header first (the Elegoo kit has spares) [unverified: exact kit contents].

**Multimeter checks before any power (AstroAI AM33D)**
1. Continuity/Ω mode: **5V ↔ GND**, **VIN ↔ GND**, **XT30 + ↔ −**, and **J4 middle ↔ GND** should all read **not shorted** (no beep). Some kΩ through LEDs and caps is normal.
2. Continuity between each pair of adjacent header pins: no beeps.
3. Confirm the J4 cap position and that exactly two frequency caps are on the 200k positions.
4. Power the Uno by USB only, with no VDRV source: `LED_PWR` should light, and **5V ↔ GND** should read ~5 V.
5. Only then add the drive supply (Phase B).

**Transducer leads**
- Shield/braid or black → **top pin ("GND"/OUTB)**. Center/red → **bottom pin (SIG)** [repo README].
- If both leads look the same: run it both ways in water and keep the orientation with the lower noise floor. Neumi's photo shows wrong polarity gives visibly more powerline noise.
- Keep leads ≤10 cm or use coax with the shield on the "GND" pin. **Don't** connect that lead to any other ground.

---

## 3. Phase B: power

**B1. First light, no boost (simplest):** 12 V 2 A barrel → Uno jack, and J4 on **VDRV–VIN**.
- The Uno's input diode gives VIN ≈ 11.3 V, and after D1 VPWR ≈ 10.5 V [est]. README: "use VIN when the transducer operates at 12 V max."
- USB from the Mac also stays plugged in for data.

**B2. Full power, MT3608 to 15–20 V via XT30:**
1. **Measure before you connect.** MT3608 modules can ship at an arbitrary setting, and the chip can output up to 28 V (input 2–24 V, 1.2 MHz, 4 A switch limit) [DS: Aerosemi]. AITRIP's listing says input 2–15 V and 2–24 V in different places, so keep the input ≤12 V [DS: Amazon].
2. Power the module alone, from its USB-C (any 5 V phone brick) or VIN+/VIN− from the 12 V supply. Put the meter on VOUT+/VOUT− (DC V) and turn the multi-turn brass screw slowly. It can take 10–20 turns before anything changes, and the direction varies by module.
3. **Set 12 V first.** Wire VOUT+ → XT30 "+", VOUT− → XT30 "−" (twist the leads), move J4 to **XT30–VDRV**, and confirm `LED_XT30` lights. Test.
4. Raise to **15 V, then 18 V, then 20 V**, re-measuring each time and comparing echo strength. **Never above 22 V** (Neumi: MT3608 gets unstable). The board max is 28 V.
5. Note: the firmware writes `0x16 = 0x0F`, which enables VDRV regulation at **20 V**. VDRV tracks just below VPWR until VPWR > ~20.1 V [DS]. With D1's drop, 20 V in gives ~19 V VDRV. Fine.
6. Ground: MT3608 VIN− and VOUT− are common, so a USB brick's ground becomes the board's ground. That's fine, since phone chargers are isolated.
7. Alternative: Neumi's mod [repo photo], with MT3608 IN from the shield's 5V/GND pins (USB 5 V) and OUT+ soldered to the **middle pin of J4**, and **no J4 cap**.

**What powers the Uno:** USB from the Mac (always, for data). Add the 12 V barrel only in B1.

---

## 4. Phase C: firmware and software bring-up on the Uno (Mac)

**Toolchain (agent-friendly CLI)**
```bash
brew install arduino-cli uv
arduino-cli core update-index && arduino-cli core install arduino:avr
git clone https://github.com/Neumi/open_echo && cd open_echo/TUSS4470_shield_002
arduino-cli board list          # Uno shows as /dev/cu.usbmodem* (16U2) or /dev/cu.usbserial* (CH340)
```

**Edit `arduino/TUSS4470_arduino/settings.h`** (it ships set for 40 kHz):
```c
#define DRIVE_FREQUENCY 200000           // Timer1 divider = 39 -> exactly 200.0 kHz
#define FILTER_FREQUENCY_REGISTER 0x1E   // 206.05 kHz BPF (Neumi's table lists 0x1E for this Alibaba transducer); also try 0x1D = 196.78 kHz
#define NUM_SAMPLES 1800                 // Uno RAM max; 1800 x 13.2 us = 23.8 ms ≈ 17.1 m @1440 m/s
#define BLINDZONE_SAMPLE_END 100         // was 450 (= 4.3 m!). 100 ≈ 0.95 m; tune to just past ring-down
#define THRESHOLD_VALUE 0x1F             // bit4 enables comparator; threshold = 0.04*15+0.4 = 1.0 V
#define USE_DEPTH_OVERRIDE 1             // use strongest echo after blind zone (more robust at first)
```
Notes:
- The Uno can only make 200.0, 205.1 (divider 38) or 195.1 kHz (divider 40). The transducer is 200 ±4 kHz, so try all three and keep the brightest bottom.
- The firmware also sets LNA gain 10 V/V (`0x13=0x01`). 15 or 20 V/V (`0x00`/`0x02`) are worth trying for deep water.

```bash
arduino-cli compile -b arduino:avr:uno arduino/TUSS4470_arduino
arduino-cli upload  -b arduino:avr:uno -p /dev/cu.usbmodemXXXX arduino/TUSS4470_arduino
```

**Python viewer (desktop, PyQt). Use Python 3.11:**
```bash
uv venv -p 3.11 .venv && source .venv/bin/activate
uv pip install -r requirements.txt
python echo_interface.py        # pick the port, press c; close any Arduino serial monitor first
```
Top of `echo_interface.py`: `NUM_SAMPLES = 1800`, `SAMPLE_TIME = 13.2e-6`, `SPEED_OF_SOUND = 1440` (water) or `343` (air).
- On 3.12+, either use 3.11 or replace line 887 with `app.setStyleSheet(qdarktheme.load_stylesheet())`.
- Alternative browser UI (Python ≥3.11): `cd web && uv venv -p 3.11 && uv pip install -r requirements.txt && python -m uvicorn --host 0.0.0.0 --port 8000 app:app` → http://localhost:8000. It has hover-depth, which is handy for fish.

**Frame format** (identical for serial and UDP) [repo]: `0xAA | depth_index u16 LE | temp×100 i16 | vDrv×100 u16 | samples[N] u8 | xor checksum`.
- Uno rate ≈ 1 / (23.8 ms capture + 72 ms serial @250 kbaud + 10 ms delay) ≈ **9 pings/s** [calc].

**Tests and what you should see**
1. **Air (no water):** point it at the ceiling from ~1 m, `SPEED_OF_SOUND=343`. You should see a bright band at the top (ring-down) and a line at the ceiling distance.
2. **Bucket/tub:** the transducer face must be *wet*, with no air bubble on the face. Bottom echoes at 30–40 cm are probably inside the ring-down (Neumi's 19 mm 228 kHz piezo rang out to about 0.6 m in a lake test). You'll mostly see a **ladder of evenly spaced bands**, which are multiple reflections. **The spacing between bands = water depth**, and that's your depth sanity check.
3. **Real test:** a pool, dock, or lake with known depth (tape measure + weight). Expect a sharp bottom line well past the blind zone.
   - Depth error should be within a few percent. Correct with water temperature: c ≈ 1426 m/s at 5 °C, 1447 at 10 °C, 1466 at 15 °C, 1482 at 20 °C [calc, standard approximation].
4. Then sweep: VDRV 12 → 20 V, BPF 0x1D vs 0x1E, LNA gain, and drive frequency. Log screenshots for each.

---

## 5. Phase D: ESP32-S3 port

**Wiring (OpenEcho shield on stacking headers → jumper wires → Hosyond ESP32-S3)**

| Shield pin | Signal | ESP32-S3 GPIO | Why this pin |
|---|---|---|---|
| D13 | SCLK | **GPIO12** | FSPI CLK default |
| D12 | SDO/MISO | **GPIO13** | FSPI Q default |
| D11 | SDI/MOSI | **GPIO11** | FSPI D default |
| D10 | NCS | **GPIO10** | FSPI CS0 default |
| D9 | IO_2 (burst clock) | **GPIO16** | RMT/LEDC output |
| D8 | IO_1 | **GPIO15** | hold HIGH |
| D2 | OUT_4 | **GPIO17** | interrupt in (optional) |
| D3 | OUT_3 | **GPIO18** | optional |
| A0 | VOUT | **GPIO1** | ADC1_CH0 |
| **5V header pin** | TUSS VDD | **3V3 pin** | makes all IO 3.3 V (see finding 1) |
| GND (×2) | GND | GND | two wires, short |
| 3.3V header pin | (pass-through only) | leave open | nothing on the shield uses it |
| VIN | — | leave open | — |

- Spare pins for later: GPIO2 = VDRV sense divider (e.g. 100k/15k → 20 V reads 2.6 V), GPIO4 = battery sense divider, GPIO8/9 = I²C (MPU6050/GY-521 tilt), GPIO21 = DS18B20 water temp.
- **Avoid:** GPIO0/3/45/46 (strapping), 19/20 (USB), 35–37 (octal PSRAM), 43/44 (UART0), and 38/48 (onboard RGB LED on many S3 boards) [Espressif; check Hosyond silkscreen].
- **VDRV:** MT3608 → XT30, J4 on XT30–VDRV (same as Uno Phase B2).

**Logic-level answer:** no shifter needed with the wiring above. TUSS VIH = 0.7·VDD = 2.31 V at 3.3 V, and outputs swing to VDD [DS].

**Analog range:** with VDD 3.3 V and `VOUT_SCALE_SEL=0`, VOUT peaks near 3.3 V. The ESP32-S3 ADC at `ADC_ATTEN_DB_12` is nominally 0–3.1 V, with a **guaranteed effective range of 0–2.9 V** [DS]. So expect strong echoes and ring-down to clip, which is harmless for depth. If you want headroom, lower the log-amp slope (`DEV_CTRL_1` 0x12, `LOGAMP_SLOPE_ADJ` 0x4 = 2.6 vs 3.0 V/V, which needs `LOGAMP_FRC`) before adding a resistor divider [DS; untested].

**Sampling:**
- Use ESP-IDF `adc_continuous` (or Arduino-ESP32 v3 `analogContinuous()`) on ADC1_CH0 at **83,333 Hz**, 12-bit, DMA. Downshift to 8 bit (`>>4`) to keep the frame format.
- Samples needed: 20 m ≈ 2,315, 30 m ≈ 3,472.
- Align time-zero by detecting the transmit ring-down edge in the data. That self-corrects the jitter between starting the ADC and starting the burst.
- **Don't use ADC2** (WiFi owns it).

**Burst generation:**
- Use the **RMT** peripheral to emit exactly 16 cycles of 200 kHz on GPIO16. At 10 MHz resolution that's 25 ticks high and 25 low per item. LEDC also works, but gating it is messier.
- Start the burst within **64 µs** of writing `TOF_CONFIG` (0x1B=0x01). Otherwise the chip flags `DRV_PULSE_FLT` (default deglitch 64 µs) [DS].
- SPI mode 1, ~1 MHz, MSB first, and the same parity/register helpers as the Uno code.

**Init registers** (same as Uno): `0x10=0x1E` (BPF), `0x16=0x0F` (VDRV regulate @20 V, not Hi-Z), `0x1A=0x0F` (burst pulses), `0x17=THRESHOLD`, `0x13=LNA gain`.
- Optional noise fix: set `DIS_VDRV_REG_LSTN` (bit 6 of 0x16) so VDRV doesn't recharge mid-listen [DS §7.3.1].

**Firmware architecture**
- **Core 1 "sonar" task:**
  1. Arm the ADC.
  2. Write 0x1B=1.
  3. RMT burst.
  4. Collect N samples (~28 ms for 20 m).
  5. Write 0x1B=0.
  6. Bottom detect (blind zone → threshold/max, median over last 5 pings).
  7. Fish candidates (blobs above noise+kσ between blind zone and bottom−10 cm).
  8. Fill the frame (`temp` = DS18B20, `vDrv` = divider reading).
  9. Push to a FreeRTOS queue.
- **Core 0 "net" task:**
  - **SoftAP** "fishtvt" (phone joins it directly, no router; the AP stays awake). Or **STA** to an iPhone hotspot with "Maximize Compatibility" on, which forces 2.4 GHz.
  - Send each frame as **UDP** (port 5005 for the desktop app, 9999 default for the web app). Frames >1472 B get IP-fragmented; that works, as the Pico W port shows.
  - Run a **WebSocket** server for the phone UI, and serve a static web app from LittleFS.
- **Control channel:** JSON over WebSocket (frequency, BPF, gain, blind zone, samples, ping rate, VDRV level), persisted in NVS.
- **OTA updates are mandatory before you seal the puck.**
- Noise hygiene: avoid WiFi TX during the ~30 ms capture window (send between pings), keep the MT3608 and its wires away from the transducer leads, and add a ferrite/LC on the VDRV feed if you see 1.2 MHz hash [est].
- Ping rate: 10 Hz is easy (a 30 m round trip is 41 ms). 2.5 KB × 10/s = 25 KB/s, which is trivial over WiFi.

**Tooling:** Arduino-ESP32 core 3.x via `arduino-cli` (`esp32:esp32:esp32s3`, enable PSRAM "OPI"), or ESP-IDF 5.x if you want direct `adc_continuous`/RMT control. Flash via the board's UART USB-C port [unverified which port is which on the Hosyond board].

---

## 6. Phase E: battery, charging, power budget

Planned chain: LiPo 1200 mAh (#258) → BQ24074 (#4755) LOAD → Pololu S13V10F5 5 V → dev board 5V pin → onboard LDO 3.3 V.

Facts [DS]:
- **BQ24074 board:** 5–10 V input (28 V protected), LOAD ≤4.4 V with power-path sharing, ships set to **1000 mA** charge. **Solder the 500 mA jumper**, because Adafruit says charge #258 at ≤500 mA. Optional 10k NTC.
- **LiPo #258:** 34×62×5 mm, 23 g, protection cutoff 3.0 V, 2 A-rated leads.
- **S13V10F5:** 2.8–22 V in, 5 V out, 1 A typ, **10–20 mA quiescent, no enable pin.**
- **S7V8F3:** 2.7–11.8 V in, 3.3 V out, 0.5–1 A, **<0.1 mA quiescent, SHDN pin** (same $9.95).
- **ESP32-S3:** TX 802.11b @20.5 dBm peak 355 mA; RX 95 mA.
- **TUSS4470:** VDD 11.5 mA while ranging, VPWR 0.24 mA plus VDRV recharge (10/20 mA current source).

| Load | Planned chain (5 V + LDO) | Recommended (S7V8F3 → 3V3 pin) |
|---|---|---|
| ESP32-S3 avg, SoftAP streaming [est 130 mA @3.3 V] | burns 0.65 W at 5 V | 0.43 W |
| TUSS VDD 11.5 mA | 0.06 W | 0.04 W |
| MT3608 + VDRV [est] | 0.05 W | 0.05 W |
| Regulator efficiency | ~85% | ~90% |
| **Battery draw** | **~0.89 W ≈ 241 mA** | **~0.57 W ≈ 154 mA** |
| **Runtime, 1200 mAh × 90% usable** | **~4.5 h** | **~7 h** |
| WiFi TX peak at battery | ~630 mA | ~400 mA |

All rows are [calc/est]. Measure real current with the AM33D in series (mA jack) and update.

**Risks and fixes:**
- **Brownouts on TX bursts.** Add 470 µF low-ESR on the 5 V (or 3.3 V) rail at the ESP32, plus 100 µF at the MT3608 input.
- **Feeding the 3V3 pin directly** bypasses the onboard LDO. Don't also plug in USB unless you've checked the board's VBUS diode/LDO back-feed [unverified for Hosyond]. While on the bench, it's simplest to power from USB only.
- **MT3608 input:** take it from BQ24074 LOAD (3.0–4.4 V). Boosting to 20 V is an 81–85% duty cycle, under the 90% max [DS + calc].
- **On/off in a sealed puck:**
  - S7V8F3 SHDN pin + a **reed switch** + an external magnet. This is my recommendation.
  - Or a reed switch in series with the battery (rated ≥1 A).
  - Deep sleep alone isn't enough with the S13V10F5's 10–20 mA quiescent draw.
- **LiPo safety:**
  - Don't charge below 0 °C or above ~45 °C. A sun-baked puck gets hot, so use a light-colored housing.
  - Add the NTC to the BQ24074.
  - Keep a fuse or PTC (~1 A) on battery+.
- **Charge time** at 500 mA: ~2.5–3 h [est].
- **ATTEND 303D-L186F020/M020:** IP67, 4 mm pitch, $9.04 / $9.97, **0 in stock, 12-week lead** on DigiKey today. The O-ring 303-0011 is in stock ($0.37).
  - Alternatives: generic IP67/IP68 2-pin magnetic pogo connectors, or a **Qi wireless receiver coil → BQ24074 IN**, which gives a fully sealed puck with no contacts to corrode.

---

## 7. Phase F: puck, waterproofing, mounting

**Transducer:**
- The face must touch water directly. Any air gap (even a thin layer of plastic with air behind it) kills 200 kHz.
- Mount it through the bottom with the face flush or slightly proud, sealed with marine epoxy or polyurethane sealant around the housing, or potted.
- Point it straight down, centered under the center of mass.

**Orientation and tilt:**
- The beam half-angle is 7°. A tilt of more than ~5° moves the spot and weakens bottom returns.
- Make it self-righting: battery and transducer low, a wide waterline, and the line tie point near the waterline at the center.
- Use the kit's **GY-521 (MPU6050)** to log tilt and drop or flag pings when tilt > 5°.

**Buoyancy:** mass (g) must be less than submerged volume (cm³) in fresh water.
- Weigh everything first: transducer, board stack, battery (23 g), and housing.
- Example: 250 g total in a 90 mm diameter puck (63.6 cm² waterplane) floats at ≈4 cm draft [calc].
- Leave ≥30–50% reserve buoyancy so waves don't wash over the antenna.

**Antenna and WiFi:**
- 2.4 GHz doesn't pass through water at all. The ESP32-S3-WROOM-1 PCB antenna must sit **at the top of the puck, above the waterline, away from the battery and ground planes**, with no metal or carbon-filled filament around it.
- Estimates (two-ray ground model, 18 dBm, −80 dBm target, 10 dB margin; phone at 1.5 m):

  | Antenna height above water | Estimated range |
  |---|---|
  | 5 cm | ~40 m |
  | 15 cm | ~75 m |
  | 30 cm | ~105 m |

  All [calc/est]. Real lakes with waves and a hand blocking the phone will be worse.
- **Cheap de-risk test (do it early):** put a bare ESP32 in a zip bag on a foam float and walk away with a phone running a ping/RSSI page.
- For more range:
  - Use a short mast or whip.
  - Use ESP-NOW **long-range (LR) mode** to a second ESP32 on shore or a boat (you have 3) that relays to the phone [est].
  - Or use the WROOM-1U (u.FL) variant with an external antenna.

**Sealing approaches:**
- 3D print in **PETG or ASA**: 4+ perimeters, 100% infill around threads and O-ring grooves. Then seal the outside with epoxy (e.g., XTC-3D) because FDM walls can wick water.
- Use a face or radial **O-ring gland** lid (silicone grease), or a threaded lid with O-ring.
- Put a silica gel pack inside against condensation.
- Use a cable gland (PG7) only if the transducer cable must pass through.
- **Pressure/leak test** in a bucket before electronics go in. Try the "tissue inside, dunk 30 min" test.

**Line attachment:** use a stainless eyelet or swivel molded or epoxied into the top rim near the center, so pulling the line doesn't tip the puck far. Check local fishing regs before attaching electronics to line [unverified].

---

## 8. Phase G: app side

**Pipeline:** ESP32 does sampling, bottom detection, and the 8-bit frame. Each frame goes out over UDP (to the Mac apps) and WebSocket (to the phone). The phone renders a waterfall with a depth readout and records sessions.

**MVP v0 (zero code):** point the ESP32's UDP at the Mac and use Neumi's desktop app (`SAMPLE_TIME=12.0e-6`, `NUM_SAMPLES` matched) or the web app.

**MVP v1 (phone, no app install):** the ESP32 serves a single-page web app at http://192.168.4.1 that has:
- a canvas **waterfall** (one column per ping, color = echo strength, auto-gain from noise floor and 99th percentile)
- a big **depth** number (median of last 5 pings)
- tap-to-read depth
- battery %, water temp, and tilt
- a settings drawer (range, gain, sensitivity, ping rate)
- **Record/replay**: dump raw frames to a file. Record real lake data once, then iterate offline with agents and unit tests against real data.

**Fish marks:**
- With a **stationary bobber**, fish appear as short horizontal streaks or blips while they're inside the 1–2 m beam footprint. A **retrieved or drifting** bobber produces partial arches.
- Detection: blobs above noise+kσ, more than 10 cm above the bottom, lasting ≥2 pings, with size from echo strength (rough).
- Show them as icons with depth labels, like a commercial unit's "fish ID."

**Gotchas:**
- Browser geolocation needs HTTPS (a secure context), so an `http://192.168.4.1` page can't get GPS. Use a native app, a Mac relay, or log GPS separately [DS: web platform rule].
- iOS may warn that "fishtvt" has no internet. Stay connected anyway.

**Stretch goals:**
- native iOS/SwiftUI app (Network.framework UDP/WebSocket)
- GPS-tagged depth → **bathymetry map** of a lake
- water-temperature profile (DS18B20)
- temperature-corrected sound speed
- bottom hardness (second-echo strength)
- dual frequency (TUSS supports 40 kHz–1 MHz)
- ML fish/no-fish classifier on recorded data
- NMEA DBT out (`NMEA_DBT_OUT.ino` exists)
- v003 board (on-board boost + voltage monitor) when Neumi releases it

---

## 9. Risks and unknowns

| Risk | Impact | Mitigation |
|---|---|---|
| Board version or JLC-populated parts differ | wrong assembly | read silkscreen; inspect J1/J4/JP1–6 |
| MT3608 out-of-box voltage >28 V | fried board | measure unloaded before connecting |
| Transducer "GND" lead tied to ground | shorted H-bridge | keep the transducer floating (only J2) |
| Blind zone/40 kHz defaults | "no bottom" | settings in §4 |
| Python ≥3.12 | app crash | Python 3.11 |
| Shield at 5 V on ESP32 | damaged ESP32 GPIO | 3.3 V into shield "5V" pin |
| ADC clipping >2.9 V | flat-topped strong echoes | fine for depth; reduce slope if needed |
| WiFi TX noise in echoes | false targets | send between pings; ferrite; DIS_VDRV_REG_LSTN |
| WiFi range from water level | dropouts at 30–50 m | raise antenna; LR relay ESP32 |
| Tilt from waves/line | lost bottom | self-righting design; IMU gating |
| Small 14° footprint | few fish marks | expectation-setting; drift/retrieve; consider wider-beam transducer later |
| ATTEND connectors backordered | charging design stalls | Qi coil or generic magnetic pogo |
| LiPo heat/cold/leak | safety | NTC, PTC, light housing, leak test |
| Transducer size/weight unknown | puck sizing | measure first |

---

## 10. Phased checklist and what to buy

**Phase 0: verify (today, $0)**
- [ ] Board silkscreen = v002; list which TH parts JLC populated
- [ ] Measure and weigh the transducer; identify leads (braid/black = "GND")
- [ ] Install `arduino-cli`, `uv`, Python 3.11; clone open_echo

**Phase 1: assemble the main shield (~1–2 evenings)**
- [ ] Practice joints, then stacking headers, J2 terminal, XT30 (if needed)
- [ ] Caps: cFLT 200k + cINN 200k; J4 on VDRV–VIN
- [ ] Multimeter short checks pass
- Buy if missing: flux pen ($6–8), solder wick ($5), 22 AWG silicone wire ($10–15), double-sided foam tape. **~$20–30 [est]**

**Phase 2: first light (Uno, 12 V via VIN)**
- [ ] Flash with the 200 kHz settings; desktop app on Python 3.11
- [ ] Air ceiling test → tub "ladder" test → measured-depth test

**Phase 3: full power**
- [ ] MT3608 measured unloaded → 12 V → XT30, J4 to XT30–VDRV
- [ ] Step 15/18/20 V; tune BPF/gain/blind zone; lake or pool test with a laptop

**Phase 4: ESP32-S3 wired port**
- [ ] Wiring per §5 (3.3 V into the shield "5V" pin)
- [ ] SPI register read-back works (read 0x10 back = 0x1E)
- [ ] Continuous ADC at 83.3 kHz + RMT burst + UDP frames into Neumi's app
- [ ] WebSocket + phone waterfall page; OTA working
- [ ] WiFi-over-water range test (bare ESP32 in a bag on a float)
- Buy: nothing (kit jumpers), maybe 470 µF caps ($1–5)

**Phase 5: power system**
- [ ] BQ24074 set to 500 mA; LiPo; regulator; MT3608 from LOAD
- [ ] Measure current; runtime test; brownout test during WiFi bursts
- Buy:
  - Adafruit #258 ($9.95)
  - #4755 ($14.95)
  - **Pololu S7V8F3 #2122 ($9.95)**, instead of or in addition to S13V10F5 #4083 ($9.95)
  - reed switch + magnet (~$3–5 [est])
  - 10k NTC (~$1 [est])
  - 1 A PTC (~$1 [est])
  - **~$40–45 + shipping**

**Phase 6: puck v1**
- [ ] Leak-test an empty print; transducer potting; antenna up top; reed switch; charging port (ATTEND ~$19.40 if in stock, or Qi receiver ~$5–10 [est])
- [ ] IMU tilt logging; float test in a tub for draft and tilt
- Buy: PETG/ASA filament or print service, O-rings, marine epoxy, silica gel, eyelet. **~$25–50 [est]**

**Phase 7: app MVP + field tests:** record sessions, tune detection, depth vs tape-measure.

**Phase 8: stretch:** GPS mapping, temperature, native app, relay ESP32, v003 board.

Rough remaining spend for a working sealed v1: **~$90–130** [est], mostly power and puck.

---

## Sources
- Neumi/open_echo repo: README; `TUSS4470_shield_002/{README.md, getting_started_*.md, arduino/*, echo_interface.py, web/*}`; `development/PICOW2040_TUSS4470/*`; shield v002 KiCad PCB/BOM/CPL; `documentation/images/{shield_pinout.png, TUSS4470_MT3608.jpg, lake_test200kHz.jpg}`; issues #4, #10, #19, #20; PR #17.
- TI TUSS4470 datasheet SLDS251A (May 2022): https://www.ti.com/lit/ds/symlink/tuss4470.pdf (pinout, abs max, VDD 3.1–5.5 V, VIH 0.7·VDD, VDRV_CTRL 0x16, DEV_CTRL_2 0x13, BPF table, CINN/CFLT equations, direct drive 2×VDRV).
- Transducer: https://www.alibaba.com/product-detail/Range-customization-lakes-river-surveys-no_1600829423846.html (LH-SS200-02A specs).
- ESP-IDF esp32s3 `soc_caps.h` (v5.3: SOC_ADC_SAMPLE_FREQ_THRES_HIGH 83333); ESP32-S3 ADC docs (DB_12 0–3100 mV; effective 0–2900 mV per datasheet); ESP32-S3 module datasheet current table.
- MT3608 datasheet (Aerosemi): https://mm.digikey.com/Volume0/opasdata/d220001/medias/docus/8907/MT3608.pdf
- Adafruit #4755, #258; Pololu #4083, #2122; DigiKey ATTEND 303D-L186F020, 303D-L186M020, 303-0011 pages.
- Hackaday (2025-01-24) and hackaday.io project 196793 (Neumi's build notes).
- Neumi STM32 all-in-one gist: https://gist.github.com/Neumi/07914c59210a4e1291520d336d150dad (uses BPF 0x1D for 200 kHz).
- matztam/open_echo_cyd_display (ESP32 display, not a driver port).
