# firmware/esp32 — fishtvt on the ESP32-S3 (replaces the Uno)

Arduino C++ firmware for the **Hosyond ESP32-S3 N16R8** driving the **OpenEcho TUSS4470 shield v002**. It is a port of Neumi's Uno sketch (`TUSS4470_shield_002/arduino/TUSS4470_arduino/`) with the same 200 kHz settings as [../uno/settings.h](../uno/settings.h).

> **Status: compiles; bench-tested on hardware (self-test, bucket pings, phone page over AP).** Do each step below in order. **Jake decides every wiring step; agents ask Jake before any hardware change.**

What it does:

- Sends the **same `0xAA` frame** as the Uno (1 + 6 + 1800 + 1 bytes, XOR checksum) over USB serial at **250000 baud**. The OpenEcho desktop viewer and `app/sonar_check.py` read it unchanged.
- Makes Wi‑Fi **`fishtvt`** / **`fishfish123`**. It broadcasts each frame over UDP on **5005** (desktop viewer) and **9999** (OpenEcho web app), and serves a **fish-finder phone page** at **http://192.168.4.1** (echogram waterfall, depth readout, gain/range/pause). The page is embedded in flash — no internet/CDN.
- At boot, it writes the TUSS4470 registers, reads them back, and prints **`SELFTEST PASS`** or **`SELFTEST FAIL`**. The onboard LED turns **green** for pass, **red** for fail.

Files: [fishtvt_esp32/fishtvt_esp32.ino](fishtvt_esp32/fishtvt_esp32.ino), [fishtvt_esp32/settings.h](fishtvt_esp32/settings.h).

## Wiring (12 jumpers: 10 signal/power + 2 GND)

The shield stays on its stacking headers; jumper from the shield's header sockets to the ESP32. **Do this with everything unplugged.**

| # | Shield header pin | Signal | ESP32-S3 pin |
|---|---|---|---|
| 1 | D13 | SCLK | GPIO12 |
| 2 | D12 | SDO (MISO) | GPIO13 |
| 3 | D11 | SDI (MOSI) | GPIO11 |
| 4 | D10 | NCS | GPIO10 |
| 5 | D9 | IO_2 (burst) | GPIO16 |
| 6 | D8 | IO_1 (held HIGH) | GPIO15 |
| 7 | D2 | OUT_4 (not used yet) | GPIO17 |
| 8 | D3 | OUT_3 (not used yet) | GPIO18 |
| 9 | A0 | VOUT (echo) | GPIO1 |
| 10 | **5V** | TUSS4470 VDD | **3V3** (yes, the shield's 5V pin gets 3.3 V) |
| 11 | GND | ground | GND |
| 12 | GND | ground | GND |

- **Leave the shield's 3.3V pin and VIN pin unconnected to the ESP32.** Never put 5 V or 12 V on any ESP32 pin.
- Jumpers 7 and 8 are optional; they are not used by this firmware yet.
- Keep the jumper caps exactly as on the Uno: cFLT 200 kHz and cINN 200 kHz.

## Flash it (Mac)

Same tools as the 2026-12-05 bench test: `arduino-cli` with the `esp32:esp32` core 4.0.0. Use the board's **COM** USB-C port.

```bash
cd ~/path/to/fishtvt
arduino-cli board list          # find /dev/cu.usbmodem... (it was /dev/cu.usbmodem5CE60325551)
arduino-cli compile --fqbn esp32:esp32:esp32s3 firmware/esp32/fishtvt_esp32
arduino-cli upload -p /dev/cu.usbmodem5CE60325551 --fqbn esp32:esp32:esp32s3 firmware/esp32/fishtvt_esp32
```

If the upload can't connect: hold **BOOT**, tap **RST**, release **BOOT**, then retry. The default FQBN works. The 16 MB / OPI PSRAM variant also compiles (`esp32:esp32:esp32s3:FlashSize=16M,PSRAM=opi,PartitionScheme=app3M_fat9M_16MB`), but it is not needed.

## Step A — self-test (transducer unplugged, NO drive voltage)

Only USB to the ESP32. The transducer is off J2, and there is no XT30 or 12 V.

```bash
arduino-cli monitor -p /dev/cu.usbmodem5CE60325551 -c baudrate=250000
```

Press **RST** on the ESP32. PASS looks like this:

```text
=== fishtvt ESP32 self-test (TUSS4470 SPI) ===
  reg 0x10 BPF_CONFIG_1 (filter)        wrote 0x1E read 0x1E  ok
  reg 0x16 VDRV_CTRL                    wrote 0x0F read 0x0F  ok
  reg 0x1A BURST_PULSE                  wrote 0x0F read 0x0F  ok
  reg 0x17 ECHO_INT_CONFIG (threshold)  wrote 0x1F read 0x1F  ok
  reg 0x13 DEV_CTRL_2 (LNA gain)        wrote 0x01 read 0x01  ok
SELFTEST PASS
ADC: asked 75758 Hz, measured ... Hz (... us/sample; viewer assumes 13.20)
```

The LED turns green, and then binary gibberish starts. **The gibberish is the sonar data; that's normal.** Press Ctrl+C to quit.

- **FAIL with all reads `0x00`:** check SDO→GPIO13, 3V3→shield 5V pin, and GND.
- **FAIL with all reads `0xFF`:** check NCS→GPIO10, SCLK→GPIO12, and SDI→GPIO11.
- **On FAIL, the firmware does not stream.** It repeats `SELFTEST FAIL` every 2 s.
- **Unknown:** whether the TUSS4470 answers SPI with no drive voltage (VPWR) at all. If the wiring checks out and it still fails, tell Jake. He decides whether to add drive voltage (still with the transducer unplugged) and re-test.
- For clean, repeating text with no gibberish, set `SELFTEST_ONLY 1` in `settings.h` and re-flash.

## Drive voltage (VPWR) without the Uno — **Jake decides; ask before wiring**

On the Uno, the chip's drive power came from the Uno's VIN pin through J4 on **VDRV–VIN**. The ESP32 has no 12 V pin, so the shield needs drive voltage from somewhere else. **Pick ONE option. Never both.** Power the ESP32 over USB first, add drive voltage second, and remove drive voltage first.

**What the v002 board does** (from Neumi's `TUSS4470_shield_002/TUSS4470_shield_hardware/TUSS4470_shield.kicad_pcb` netlist):

- J4 middle pin (`VCC`) → 1N4001 (D1) → 10 Ω (R1) → TUSS4470 **VPWR** (U1 pin 20). The chip sees the input minus about 0.7–1 V.
- J4 "XT30" pin = the XT30 connector J1 positive (net `J1-Pin_2`), plus the XT30 LED via R5 2.2 kΩ.
- J4 pin "VIN" side = net `A1-VIN`. That net is only the **VIN header pin** (A1 pad 8 / J7 socket pin 8), **J4**, and the VIN LED (R4 1 kΩ → D3 → GND). **Nothing else on the shield uses VIN.**
- The **5V** header pin goes only to TUSS4470 VDD (U1 pin 10), its 10 nF cap, and the power LED (330 Ω). The **3.3V** header pin connects to nothing on the shield.

**Option (a) — MT3608 into the XT30 (the build plan's way)**
1. Power an MT3608 from USB-C (a phone charger or power bank, not the ESP32).
2. With nothing connected to its output, turn the screw until a **multimeter reads 12.0 V** on OUT+/OUT−.
3. Unplug it, then connect OUT+ → XT30 red (+) and OUT− → XT30 black (−).
4. Move the J4 cap to **XT30–VDRV**.

**Option (b) — 12 V into the shield's VIN header pin**
1. J4 cap on **VDRV–VIN** (like the Uno setup).
2. 12 V+ → the shield **VIN header pin**; 12 V− → a shield **GND** pin.
3. The netlist says this is safe, because VIN only reaches J4 and an LED. But the **VIN pin must never touch any ESP32 pin**, and the 12 V supply's ground must be shared with the shield/ESP32 ground.
4. Your 12 V supply has a barrel plug, so this needs a barrel-to-screw-terminal adapter or similar.

Either way: the transducer stays **unplugged** until Step A passes. Never cap J4's left pair (XT30–VDRV) while 12 V is on VIN, and never go above about 20 V.

## Step B — OpenEcho viewer over USB

Close the Arduino monitor first; only one program can hold the port. Then, from the open_echo Python 3.11 venv:

```bash
python echo_interface.py           # pick /dev/cu.usbmodem..., Connect
# or headless, from the fishtvt repo:
python app/sonar_check.py --port /dev/cu.usbmodem5CE60325551 --seconds 5 --save captures/esp32-air.npy
```

Opening the port resets the ESP32. Frames start about 2 s later, so a 5 s capture gets roughly 3 s of data.

## Step C — phone page (fish finder UI)

1. Join Wi‑Fi **`fishtvt`** (password **`fishfish123`**). The phone has no internet on this AP; that is expected.
2. Open **http://192.168.4.1** in the mobile browser (Safari or Chrome).
3. You should see:
   - A **large depth** in meters (strongest echo after the blind zone, 1440 m/s).
   - A **scrolling echogram**: each ping is one vertical color column; new pings enter on the **right** and scroll **left** (warm/bright = strong echo).
   - **Depth labels** down the left (meters) and a **grey blind zone** at the top (ring-down; first `BLINDZONE_SAMPLE_END` samples).
   - **Gain** (echo contrast), **Range** (max depth zoom: 3–17 m), and **Pause**.
4. Status line shows ping count, **measured µs/sample** (boot ADC calibration — often ~12.80 µs, not the Uno viewer’s 13.20 µs), and columns per second (~19 at full ping rate).

The ping path matches `main` when no phone is connected (`ping` → `buildFrame` → USB `Serial.write`). With a phone on the AP, the loop **drains pending HTTP** (four quick `handleClient` calls), then captures, then USB, then builds `/data` JSON in a **static buffer** (no heap `String` on request).

Reflash after firmware changes; hard-refresh the page if the UI looks like the old line trace.

For the desktop viewer over Wi‑Fi: join `fishtvt` on the Mac, open `echo_interface.py`, set UDP port **5005**, and click **Connect UDP**. UDP is only sent while someone is connected to the Wi‑Fi.

## Sample rate and depth scale

- The viewer and `sonar_check.py` assume **13.2 µs per sample** (the Uno's ADC speed). The firmware asks the ESP32 ADC (DMA continuous mode) for **75,758 Hz = 13.2 µs**, so depth scaling should match.
- The real rate is **measured at boot** and printed on the `ADC:` line (e.g. **12.80 µs** on Jake’s board vs **13.20 µs** assumed by the Uno viewer and `sonar_check.py`). If it differs from 13.2 µs by more than 0.4 µs, a warning prints. The OpenEcho desktop viewer depth will be off by that ratio; the **phone page always uses the measured rate** for depth labels and the echogram.
- Max range: 1800 samples × 13.2 µs ≈ **17 m** in water. The blind zone is still the first 100 samples (~0.95 m).

## Known gaps

- Early bring-up only (bucket / bench). Still to verify: ADC start-to-burst alignment at long range, depth accuracy vs a tape measure, and behavior on open water.
- The ESP32 ADC reads about 0–3.1 V; strong echoes may clip, which is harmless for depth.
- `temp` and `vDrv` in the frame are always 0, and OUT_4 threshold detection is not used: depth is the strongest sample after the blind zone, the same as our Uno settings.
- Wi‑Fi sends between pings, but may still add noise; set `WIFI_ENABLED 0` to compare.
