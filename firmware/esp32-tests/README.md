# firmware/esp32-tests — ESP32-S3 board checks

Standalone sketches used to prove a **Hosyond ESP32-S3 N16R8** can upload, blink, and serve a page over its own Wi‑Fi. They are **not** the OpenEcho sonar port (that will live in [../esp32s3/](../esp32s3/)).

**Do not connect the OpenEcho shield or the transducer for these tests.**

## How to run

Tools: `arduino-cli` (Homebrew) with the `esp32:esp32` core. FQBN: `esp32:esp32:esp32s3` (defaults). Plug the board's **COM** USB-C port into the Mac (CH343; no driver needed on the 2026-12-05 test).

```bash
arduino-cli board list
# use the /dev/cu.usbmodem* or /dev/cu.usbserial* port that appears

arduino-cli compile --fqbn esp32:esp32:esp32s3 firmware/esp32-tests/blink
arduino-cli upload -p PORT --fqbn esp32:esp32:esp32s3 firmware/esp32-tests/blink
arduino-cli monitor -p PORT -c baudrate=115200
```

Swap `wifi` for `blink` as needed. If an upload can't connect: hold **BOOT**, tap **RST**, release **BOOT**, then retry. If `arduino-cli board list` shows no board, unplug and replug. On this Mac, `system_profiler SPUSBHostDataType` sees USB devices; `SPUSBDataType` does not.

## Passes

- **blink:** onboard RGB LED on GPIO 48 cycles red / green / blue; serial prints the color names. (Pin 38 was not needed.)
- **wifi:** softAP SSID `fishtvt` (password in the sketch), then open **http://192.168.4.1** on a phone or Mac. Pass is a page with a fake depth and a counter that updates.

Recorded results: [docs/build-log/2026-12-05-jake-esp32.md](../../docs/build-log/2026-12-05-jake-esp32.md).
