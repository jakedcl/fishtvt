// Onboard RGB LED test for ESP32-S3 N16R8
const uint8_t LED_PIN = 48;
const uint8_t LEVEL = 40;  // dim enough to look at

void show(const char *name, uint8_t r, uint8_t g, uint8_t b) {
  rgbLedWrite(LED_PIN, r, g, b);
  Serial.printf("%s (pin %u)\n", name, LED_PIN);
  delay(1000);
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("blink test start");
}

void loop() {
  show("RED", LEVEL, 0, 0);
  show("GREEN", 0, LEVEL, 0);
  show("BLUE", 0, 0, LEVEL);
}
