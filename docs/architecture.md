# Architecture

## Signal chain

1. The **transducer** (Wuxi Lianhui LH-SS200-02A, 200 kHz, 14° beam, no built-in circuit) sits in the water.
2. The **OpenEcho TUSS4470 shield** is the driver: it generates the burst, switches to listen, and outputs an analog echo envelope on `VOUT`.
3. An **MT3608** boost module raises the drive supply to about 20 V (start at 12 V, never go above 22 V; board absolute max 28 V).
4. First test: the shield stacks on an **Arduino Uno**. Firmware talks SPI to the TUSS4470, times the burst, samples `VOUT`, and streams data over USB serial to Neumi's Python desktop app (and optionally the browser UI).
5. Product path: the same shield is wired to a **Hosyond ESP32-S3 N16R8**. The ESP32 samples the envelope, packages each ping, and sends it over Wi‑Fi (UDP to Neumi's viewers; later a WebSocket phone page served by the ESP32).
6. In the puck: a **protected 3.7 V 1200 mAh LiPo** charges through an **Adafruit BQ24074**, and a regulator feeds the ESP32. The recommended regulator is a **Pololu S7V8F3 at 3.3 V**, not the original 5 V S13V10F5. See [decision-log.md](decision-log.md).

## Why OpenEcho

OpenEcho is a TUSS4470 Arduino-shield "driver" designed by Neumi ([github.com/Neumi/open_echo](https://github.com/Neumi/open_echo)). It lets the microcontroller control and read a chosen transducer without the team designing the analog front end. Presets exist for 40 / 150 / 200 / 600 kHz. The team is targeting **200 kHz**. Longer transducer leads should use coax; see the gotcha about the terminal labelled `GND` in [technical-facts.md](technical-facts.md).

The boards in hand are almost certainly **v002**. Confirm the silkscreen reads `ver: 002 2025-05-02`. v003 has its own boost converter and a 3-pin transducer terminal.

## Shield pin map (Uno pin to TUSS4470)

| Uno pin | Signal | TUSS pin | Role |
|---|---|---|---|
| D13 | SCLK | 4 | SPI clock |
| D12 | SDO / MISO | 6 | SPI data out |
| D11 | SDI / MOSI | 5 | SPI data in |
| D10 | NCS | 3 | chip select |
| D9 | IO_2 | 8 | 200 kHz burst clock from the MCU |
| D8 | IO_1 | 7 | held HIGH |
| D2 | OUT_4 | 19 | echo threshold interrupt |
| D3 | OUT_3 | 1 | unused |
| A0 | VOUT | 9 | analog echo envelope |
| 5V | VDD | 10 | TUSS logic and analog supply |

The Vdrv selector (J4) is a 3-pin header labeled XT30 | VDRV | VIN. Its middle pin feeds a 1N4001 diode and a 10 Ω resistor into the chip's VPWR, so the chip sees roughly the input voltage minus 0.7–1 V. cFLT jumpers (15 / 3.2 / 1 nF) and cINN jumpers (106 / 21.2 / 8.2 nF) pick the frequency; the 200 kHz values match TI's formulas.

The Uno headers and the transducer terminal are not in JLCPCB's BOM, so the team solders those. Which through-hole parts JLCPCB actually populated is still to be checked by hand.

## Planned ESP32-S3 wiring (from the Nov 18 plan)

| Shield pin | Signal | ESP32-S3 | Note |
|---|---|---|---|
| D13 | SCLK | GPIO12 | FSPI default |
| D12 | SDO / MISO | GPIO13 | FSPI default |
| D11 | SDI / MOSI | GPIO11 | FSPI default |
| D10 | NCS | GPIO10 | FSPI default |
| D9 | IO_2 burst | GPIO16 | RMT output |
| D8 | IO_1 | GPIO15 | hold HIGH |
| D2 | OUT_4 | GPIO17 | optional interrupt |
| A0 | VOUT | GPIO1 | ADC1 channel 0 |
| 5V pin | TUSS VDD | 3V3 | makes the shield a 3.3 V device; no level shifter |
| GND ×2 | GND | GND | short wires |

Leave the shield's 3.3V and VIN pins open. The Hosyond board is N16R8 (16 MB flash, 8 MB octal PSRAM), so GPIO35–37 are not available. Avoid GPIO0, 3, 45, 46 (strapping), 19/20 (USB), 43/44 (console UART), and 38/48 (RGB LED on many boards). Spare ideas from the plan: GPIO2 for a VDRV divider, GPIO4 for battery sense, GPIO8/9 for I²C (GY-521), GPIO21 for a DS18B20.

## Firmware and app, at a high level

- There is no official ESP32 port of the OpenEcho driver. Neumi's Pico W and Uno R4 WiFi ports stream the same `0xAA` binary frame over UDP into the desktop and web viewers. The ESP32 port should emit that same frame.
- SoftAP name planned: `fishtvt`. UDP port 5005 for the desktop app, 9999 for the web app, plus a WebSocket for the phone UI. OTA is required before the puck is sealed.
- App versions in the plan: v0 = Neumi's apps over UDP; v1 = phone page at `http://192.168.4.1`; v2 = fish marks; v3 = stretch (native iOS, GPS map, and so on). See [build-plan.md](build-plan.md) section 8.

## Enclosure measurements

From the "MEASUREMENTS FOR ENCLOSURE" section of the Bobber Stuff doc. The doc labels the first group "Confirmed / safe to model as exact" and says they come from official drawings/specs or the team's board files. The transducer size is from a Neumi post, not from the Alibaba listing. The Nov 18 build plan still says to measure and weigh the transducer before designing the puck. Use the numbers below as a starting point, then verify.

Confirmed / safe to model, per the doc:

- OpenEcho PCB itself: 69 × 53.8 × 1.6 mm. Remeasure height after soldering and connectors.
- Adafruit 1200 mAh LiPo: 62 × 34 × 5 mm (the build plan also notes 23 g).
- Pololu S13V10F5 regulator: 12.1 × 8.9 × 4.2 mm. The recommended S7V8F3 dimensions were not recorded here.
- ATTEND 303D-L186F020 puck-side connector: about 18.65 × 6.10 × 6.10 mm. "Main housing height is 4.5 mm; total installed geometry is taller because of the underside features/pins."
- ATTEND 303D-L186M020 mating connector: about 18.65 × 6.10 × 7.70 mm, "5.00 mm working height."
- Alibaba 200 kHz transducer: Ø42 × max 30 mm tall, posted by "openechoguy," not taken from Alibaba.

Still need to measure:

- Hosyond ESP32-S3 dev board
- AITRIP MT3608 board
- Adafruit BQ24074 charger board
- ATTEND 303-0011 O-ring
- Transducer cable strain relief
- Transducer weight, cable type, and which lead is which
