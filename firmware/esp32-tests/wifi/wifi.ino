// Wi-Fi access point + web page test for ESP32-S3
#include <WiFi.h>
#include <WebServer.h>

const char *SSID = "fishtvt";
const char *PASSWORD = "fishfish123";

WebServer server(80);
uint32_t counter = 0;
bool apOk = false;

void handleRoot() {
  float depth = random(50, 401) / 100.0f;  // fake, 0.50 to 4.00 m
  counter++;
  char page[600];
  snprintf(page, sizeof(page),
           "<!DOCTYPE html><html><head><meta charset=\"utf-8\">"
           "<meta name=\"viewport\" content=\"width=device-width,initial-scale=1\">"
           "<meta http-equiv=\"refresh\" content=\"2\"><title>fishtvt test</title></head>"
           "<body style=\"font-family:sans-serif;text-align:center\">"
           "<h1>Fake depth</h1><p style=\"font-size:4em\">%.2f m</p>"
           "<p>Count: %lu</p></body></html>",
           depth, (unsigned long)counter);
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/html", page);
  Serial.printf("served #%lu depth %.2f m\n", (unsigned long)counter, depth);
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("wifi test start");
  WiFi.mode(WIFI_AP);
  apOk = WiFi.softAP(SSID, PASSWORD);
  server.on("/", handleRoot);
  server.onNotFound([]() { server.send(404, "text/plain", "not found"); });
  server.begin();
}

void loop() {
  server.handleClient();
  static uint32_t last = 0;
  if (millis() - last >= 2000) {
    last = millis();
    Serial.printf("AP %s ssid=%s ip=%s clients=%d\n", apOk ? "OK" : "FAILED", SSID,
                  WiFi.softAPIP().toString().c_str(), WiFi.softAPgetStationNum());
  }
  delay(2);
}
