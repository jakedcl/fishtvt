# Status

Last updated: 2026-11-28, evening (America/New_York)

Living snapshot. If a chat and this file disagree, this file wins. Update it in the same change as any work.

## Project

DIY sonar fishing bobber (fishtvt). OpenEcho TUSS4470 shield + 200 kHz transducer. First bring-up is on an Elegoo Uno R3 (wired). Later: ESP32-S3 over Wi‑Fi to a Mac or phone.

## Phase

Phase 1 — assemble shield. In progress. First team meetup with all parts was 2026-11-28 (Jake, Tom, Nick).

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

Not done:

- 12 V barrel test
- Flash firmware (`firmware/uno`, 200 kHz settings)
- Transducer wired
- First ping

Notes:

- The shield sitting on the Uno's tall USB-B port is normal. Put electrical tape on the port before stacking.
- Session log: [build-log/2026-11-28-jake.md](build-log/2026-11-28-jake.md)
- Photos: [underside solder joints](../hardware/photos/2026-11-28-jake-shield1-underside-solder-joints.jpg), [top jumpers set](../hardware/photos/2026-11-28-jake-shield1-top-jumpers-set.jpg)

### Shield #2 (Nick)

Soldering in progress, using the same steps as shield #1. No tests logged yet.

### Shield #3

Not started.

## Next

1. Flash Uno firmware with 200 kHz settings over USB only (Arduino IDE or arduino-cli).
2. 12 V barrel test. Leave the J4 cap on VDRV–VIN. Leave XT30 unplugged. Never put the J4 cap on the left pair while a barrel plug is in.
3. Wire the transducer. Brown/blue pin mapping is **unverified** — swap if the picture is noisy. Never connect the bare shield wire to board ground (twist it onto blue, or leave it floating). Check continuity first to see if the bare wire is already tied to a lead.
4. Nick finishes shield #2 with the same checks.

## Open risks

- Brown → bottom pin (SIG), blue → top pin (labeled GND, actually OUTB, swings about 40 V) is a best guess, not confirmed.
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
