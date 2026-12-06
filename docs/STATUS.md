# Status

Last updated: 2026-12-05 (America/New_York)

Living snapshot of **current truth** and **Next**. If a chat and this file disagrees, this file wins. Keep edits small and update this file in the same PR as the work. Session details (what you tried, captures, photos) go in [build-log/](build-log/) as `YYYY-MM-DD-<name>.md`.

## Project

DIY sonar fishing bobber (fishtvt). OpenEcho TUSS4470 shield + 200 kHz transducer. First bring-up is on an Elegoo Uno R3 (wired). Later: ESP32-S3 over Wi‑Fi to a Mac or phone.

## Phase

Phase 2 — USB firmware, viewer, and first ping. The **main shield** passed 12 V, flash, and a functional air-vs-water test. **Done when measured distance matches displayed distance in water** (not yet).

## What is true right now

- Board: Neumi OpenEcho TUSS4470 shield **v002** (`version 002`, `ver: 002 2025-05-02`).
- **Three shields** are on hand only because **JLCPCB had a purchase minimum**, plus **one transducer**. The plan is **one main shield** and maybe a **spare/test** board — not one shield per person. **Elegoo Most Complete** starter kit (first wave, 2026-10-12) — see [../hardware/inventory.md](../hardware/inventory.md).
- **Sonar / tanks:** the 200 kHz transducer has roughly **80–100 cm blind zone** (ringdown). Small fish tanks cannot show fish directly under the face; in short tanks you may only see **multiples of tank length** (2×, 3× echoes). **Real fish testing needs ≥ 1 m** of water (dock, pond, etc.).
- Controller plan: **Uno** wired bring-up → **Hosyond ESP32-S3 N16R8** (3-pack, Tom) — not the kit's bonus Mega. See [build-plan.md](build-plan.md).
- JLC populated XT30, J4 Vdrv header, and jumper headers; team solders stacking headers and J2.

## Boards

### Main shield

The current working board (older logs may still call it "Shield #1" or Jake's).

Done:

- Assembly and checks ([2026-11-28](build-log/2026-11-28-jake.md)): headers, J2, neighbor/continuity, cFLT + cINN **200 kHz**, J4 **VDRV–VIN**, XT30 unused.
- Stacked on Uno (tape on USB-B). **12 V barrel + USB.** Transducer: **brown → bottom J2 (SIG)**, **blue → top (OUTB, labeled GND)**; bare shield **taped, never to GND**.
- Firmware: upstream `TUSS4470_arduino` + [settings.h](../firmware/uno/settings.h) via **arduino-cli** (brew), core `arduino:avr` 1.8.8, board `arduino:avr:uno`, port `/dev/cu.usbmodem114101`.
- Viewer or [sonar_check.py](../app/sonar_check.py) at **250000** baud; **10 frames/s**, **0 bad checksums** (close OpenEcho viewer before headless capture).

Evidence ([2026-11-29-jake.md](build-log/2026-11-29-jake.md)):

- **Air:** ringdown ~75 samples, flat floor ~80 (σ 6.6 after sample 100).
- **Water (1 ft jar):** elevated signal **~1000+ samples** (jar reverberation, σ 21.9) — transducer drives and receives. Jar bottom echo (~sample 32) sits **inside ringdown**; range not verified.
- Viewer **vDrv** often **0.0** (telemetry not meaningful on this build; use a multimeter for 12 V).

Not done:

- Range-accuracy test at **1–2 m** (1440 m/s: 1 m ≈ sample **105**, 2 m ≈ sample **210**).

Notes:

- Optional lead swap for a quieter picture: **ask Jake first** (no agent-led hardware/wiring changes).
- Photos: [underside](../hardware/photos/2026-11-28-jake-shield1-underside-solder-joints.jpg), [jumpers](../hardware/photos/2026-11-28-jake-shield1-top-jumpers-set.jpg).

### Spare shield

Optional test board (older logs may still call it "Shield #2"). Nick assembled it and compiled firmware for it.

- [settings.h](../firmware/uno/settings.h) on GitHub; headers, J2, 200 kHz jumpers, J4 VDRV–VIN, stacked on Uno.
- Firmware compiled and **Python 3.11 viewer** running on USB (see [setup-mac.md](setup-mac.md)). Filter was briefly **0x10**; corrected to **0x1E** before track — **confirm re-upload** on the board.

Not yet passed:

- 12 V barrel, transducer wiring, first ping.

Log: [2026-11-29-nick.md](build-log/2026-11-29-nick.md).

### Third board

Unassembled extra from the JLCPCB quantity minimum. Not a planned personal shield.

## Next

1. **Range test** on the main shield at **1–2 m** (e.g. along a full bathtub). Example: `python app/sonar_check.py --seconds 5 --save tub.npy` from the open_echo 3.11 venv; log **measured vs displayed** in a new build-log page and update this file.
2. **Optional:** bring up the spare as a test board — confirm **0x1E** re-upload, then 12 V and first-ping tests (mirror the main shield). Never cap J4 left pair with barrel plugged in.
3. **ESP32-S3 swap.**

## Open risks

- Brown/blue mapping works functionally; do not rewire without Jake.
- Bare transducer shield must not connect to board GND.

## Pointers

| Need | File |
|---|---|
| Mac Uno + viewer (+ headless check) | [setup-mac.md](setup-mac.md) |
| 200 kHz `settings.h` | [../firmware/uno/settings.h](../firmware/uno/settings.h) |
| BOM / Elegoo kit contents | [bill-of-materials.md](bill-of-materials.md), [../hardware/inventory.md](../hardware/inventory.md) |
| Facts / plan / logs | [technical-facts.md](technical-facts.md), [build-plan.md](build-plan.md), [build-log/](build-log/) |