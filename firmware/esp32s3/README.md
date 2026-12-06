# firmware/esp32s3 — ESP32-S3 Wi‑Fi port

> The working port now lives in [../esp32/](../esp32/) (`fishtvt_esp32`). This page keeps the original spec notes.

Future home for the **Hosyond ESP32-S3 N16R8** driver that streams Neumi's **`0xAA` UDP frame** to the existing desktop and web viewers.

## Spec

Wiring, ADC rate, RMT burst, and networking are defined in [docs/build-plan.md](../../docs/build-plan.md) §5 and [docs/architecture.md](../../docs/architecture.md).

Important: feed the shield's **5V** header from the ESP32 **3.3 V** pin (no level shifter). Do **not** run the shield at 5 V into GPIO.

Reference ports to copy behavior from (in [Neumi/open_echo](https://github.com/Neumi/open_echo)):

- `development/PICOW2040_TUSS4470/`
- Arduino UNO R4 WiFi port in the same repo

There is no official ESP32 driver in upstream; `matztam/open_echo_cyd_display` is display-only.

## Status

Board bench test **passed** (blink + Wi‑Fi; shield not connected) — [../esp32-tests/](../esp32-tests/), [docs/build-log/2026-12-05-jake-esp32.md](../../docs/build-log/2026-12-05-jake-esp32.md). The OpenEcho driver port itself is **not started**.
