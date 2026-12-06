#pragma once
// fishtvt ESP32-S3 settings. Sonar values match firmware/uno/settings.h.

// ---------------- Sonar (same as the Uno build) ----------------
#define DRIVE_FREQUENCY 200000          // Hz, burst on IO_2
#define BURST_CYCLES 16                 // Uno toggles 32 times = 16 cycles
#define FILTER_FREQUENCY_REGISTER 0x1E  // ~200 kHz band-pass (TUSS4470 Table 7.1)
#define THRESHOLD_VALUE 0x1F            // OUT_4 threshold
#define LNA_GAIN_REGISTER 0x01          // same as upstream Uno (10 V/V)
#define NUM_SAMPLES 1800                // must match the viewer and app/sonar_check.py
#define BLINDZONE_SAMPLE_END 100        // ignore ring-down
#define USE_DEPTH_OVERRIDE 1            // depth = strongest sample after blind zone

// ADC rate. The viewer and sonar_check.py assume 13.2 us per sample (Uno),
// so ask the ESP32 ADC for 1 / 13.2 us = 75,758 Hz. The real rate is
// measured at boot and printed; the phone page uses the measured value.
#define ADC_SAMPLE_FREQ_HZ 75758
#define SOUND_SPEED_MPS 1440.0f         // water

// ---------------- Pins (docs/architecture.md) ----------------
#define PIN_SCLK 12
#define PIN_MISO 13   // shield SDO
#define PIN_MOSI 11   // shield SDI
#define PIN_NCS 10
#define PIN_IO2 16    // burst clock
#define PIN_IO1 15    // held HIGH
#define PIN_OUT4 17   // optional, not used while USE_DEPTH_OVERRIDE=1
#define PIN_VOUT 1    // ADC1 channel 0
#define PIN_RGB_LED 48

// ---------------- Self-test ----------------
// 1 = only run the register self-test every 2 s and never stream sonar data
//     (clean text in arduino-cli monitor).
#define SELFTEST_ONLY 0
// 1 = stream sonar data even if the self-test fails (for debugging).
#define STREAM_EVEN_IF_SELFTEST_FAILS 0

// ---------------- Wi-Fi ----------------
#define WIFI_ENABLED 1
#define WIFI_SSID "fishtvt"
#define WIFI_PASS "fishfish123"
#define UDP_PORT_DESKTOP 5005   // OpenEcho echo_interface.py default
#define UDP_PORT_WEB 9999       // OpenEcho web app default

#define SERIAL_BAUD 250000
