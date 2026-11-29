# Status

Last updated: 2026-11-29 (America/New_York)

Living snapshot. If a chat and this file disagree, this file wins. Update it in the same change as any work.

## Project

DIY sonar fishing bobber (fishtvt). OpenEcho TUSS4470 shield + 200 kHz transducer. First bring-up is on an Elegoo Uno R3 (wired). Later: ESP32-S3 over Wi‑Fi to a Mac or phone.

## Phase

Phase 2 — USB firmware and desktop-viewer bring-up. Shield #1 has passed 12 V, flash and a first functional ping (air vs. water). The next gate is a range-accuracy test in bigger water.

## What is true right now

- Board used tonight: Neumi OpenEcho TUSS4470 shield **v002** (silkscreen `version 002`, `ver: 002 2025-05-02`).
- Three shields and one transducer are on hand.
- JLC already populated the XT30, the J4 Vdrv header, and the jumper headers. The team solders the Uno stacking headers and the J2 transducer screw terminal.

## Boards

### Shield #1 (Jake)

Done:

- Soldered 4 stacking headers (10, 8, 8, 6) in the **outer** edge rows, inserted from the top. Joints are on the bottom.
- Soldered the 2-pin transducer screw terminal J2.
- Neighbor beep test on every adjacent pin pair (headers and terminal): no shorts.
- Top-socket-to-bottom-leg continuity on each pin: all connected.
- Jumper caps: one on cFLT 200 kHz, one on cINN 200 kHz; none on 40 kHz or CUSTOM.
- J4 cap on the middle and right pins (VDRV–VIN, next to the VIN LED) for the first 12 V barrel test. XT30 unused.

- Stacked on the Uno with tape on the USB-B port.
- USB-only power: passed. Shield 5V and VIN LEDs (red) both light on USB alone; the VIN LED lighting on USB is slightly unexpected but harmless at this voltage.
- 12 V barrel + USB: running (J4 VDRV–VIN, XT30 unused).
- Firmware: upstream sketch + fishtvt 200 kHz `settings.h` flashed with `arduino-cli` (2026-11-29).
- Transducer wired: brown → bottom pin (SIG), blue → top pin (OUTB); bare shield taped off.
- First ping: passed as a functional test. Air gives a short ringdown (~75 samples) then a quiet floor. Water in a 1 ft glass jar gives strong, long reverberation. The transducer clearly responds to water.

Not done:

- Range-accuracy test (a 1 ft jar is too small: the bottom echo is inside the blind zone)

Notes:

- The shield sitting on the Uno's tall USB-B port is normal. Put electrical tape on the port before stacking.
- Session logs: [build-log/2026-11-28-jake.md](build-log/2026-11-28-jake.md), [build-log/2026-11-29-jake.md](build-log/2026-11-29-jake.md)
- Capture/check tool: [../app/sonar_check.py](../app/sonar_check.py)
- Photos: [underside solder joints](../hardware/photos/2026-11-28-jake-shield1-underside-solder-joints.jpg), [top jumpers set](../hardware/photos/2026-11-28-jake-shield1-top-jumpers-set.jpg)

### Shield #2 (Nick)

Done/reported:

- Uno stacking headers and J2 screw terminal installed.
- cFLT and cINN jumpers set to 200 kHz; J4 set to VDRV–VIN.
- Stacked on an Elegoo Uno for USB-only work.
- Upstream OpenEcho Uno sketch compiled on Nick's Apple Silicon Mac.
- Fishtvt's exact 200 kHz [settings.h](../firmware/uno/settings.h) is now tracked.
- Python viewer setup was diagnosed: Python 3.15 installed an incompatible old theme package; Python 3.11 is required. Reproduction steps are in [../NICK.md](../NICK.md).
- OpenEcho connected to `/dev/cu.usbmodem14101` and displayed a continuously updating 1,800-sample waterfall over USB. With no powered transducer, the random speckle and jumping depth are expected noise, not a distance measurement.

Important correction:

- Nick's working copy briefly had `FILTER_FREQUENCY_REGISTER 0x10` active (100 kHz). It was corrected to `0x1E` (200 kHz). Any firmware uploaded before that correction must be rebuilt and re-uploaded.

Not yet recorded as passed:

- Confirmation that the corrected `0x1E` firmware was re-uploaded after the earlier 100 kHz build
- 12 V barrel test
- Transducer wiring
- First ping

Session log: [build-log/2026-11-29-nick.md](build-log/2026-11-29-nick.md)

### Shield #3

Not started.

## Next

1. Shield #1: range test with a target 1–2 m away (e.g., aim along a full bathtub), and log actual vs. displayed distance. 1 m ≈ sample 105 at 1440 m/s.
2. Nick confirms the Uno was rebuilt and re-uploaded with the corrected 200 kHz `0x1E` filter setting.
3. Shield #2: 12 V barrel test, transducer wiring and first ping, following shield #1's log. Never put the J4 cap on the left pair while a barrel plug is in.

## Open risks

- Brown → bottom pin (SIG), blue → top pin (labeled GND, actually OUTB, swings about 40 V) works functionally (it drives and receives). Swapping the leads to see whether one way is quieter has not been tried.
- Do not connect the transducer's bare shield to board ground.

## Pointers

| Need | File |
|---|---|
| Doc map | [README.md](README.md) |
| Facts and gotchas | [technical-facts.md](technical-facts.md) |
| Decisions | [decision-log.md](decision-log.md) |
| Step-by-step plan | [build-plan.md](build-plan.md) |
| Open questions | [open-questions.md](open-questions.md) |
| Session history | [build-log/](build-log/) |
