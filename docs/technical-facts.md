# Key technical facts and gotchas

Research citations and estimates are from the 2026-11-18 build plan. Labels used there: **[repo]**, **[DS]** (datasheet or product page), **[calc]**, **[est]**, **[unverified]**. The full procedures are in [build-plan.md](build-plan.md).

## Facts that change the plan

1. **No level shifter is needed** if the shield's 5V pin is powered from the ESP32's 3.3 V. Do not run the shield at 5 V into an ESP32.
2. **Copy the existing `0xAA` UDP frame** from Neumi's Pico W / Uno R4 WiFi ports. No official ESP32 driver port exists. `matztam/open_echo_cyd_display` is a display fed by an RP2040, not a driver port.
3. **ESP32-S3 continuous ADC tops out at 83,333 samples/s** (12 µs/sample, about 0.86 cm in water), close to the Uno's 13.2 µs. That is enough for the TUSS4470 envelope. Use **ADC1 only** (ADC2 conflicts with Wi‑Fi). 8 MB PSRAM can hold 30 m+ (about 3,500 samples).
4. **Stock firmware is 40 kHz** with `BLINDZONE_SAMPLE_END 450`, which ignores about the first **4.3 m**. For this bobber, set 200 kHz and drop the blind zone to about 80–100 samples (0.8–0.95 m), then tune.
5. **The 20 V boost rail is not the battery problem.** The chip refills its drive cap through a 10–20 mA internal current source. A 16-cycle ping is about 50 µJ [est]. Wi‑Fi dominates (about 355 mA TX peaks, 95 mA RX).
6. **Recommended power chain is 3.3 V via S7V8F3**, about 7 h [est] on the 1200 mAh cell, versus about 4.5 h on the original 5 V + LDO chain.
7. **Use Python 3.11** for Neumi's desktop app.
8. **The transducer terminal labelled GND is not ground.** It is the H-bridge **OUTB**, which swings to VDRV on every ping (about 40 Vpp across the transducer at 20 V). Never tie that lead to circuit ground or a metal chassis. If you extend the cable with coax, do not assume the shield can go to GND despite the OpenEcho note about "shield to GND."
9. **Measure every MT3608 unloaded before connecting.** Modules can ship set as high as 28 V. The chip takes 2–24 V in. Never set the drive above 22 V (board absolute max 28 V). Because of the diode drop, 20 V in is about 19 V on the drive, which is fine. The firmware regulates VDRV at 20 V.
10. **Air tests are valid at 1–1.5 m.** Neumi's table lists about 2 m max range in air. The doc line that it "doesn't work well in air <2 meters" was treated as a misread of that max-range figure, not a minimum working distance.

## Other numbers worth keeping

- Start at 12 V. For first light, 12 V into the Uno barrel with J4 on VDRV–VIN. Then MT3608 via XT30, stepping 12 → 15 → 18 → 20 V.
- Frequency caps: exactly two caps, on cFLT `200kHz` and cINN `200kHz`. Leave the 40k and CUSTOM pairs empty. (150 kHz would be 200k + CUSTOM on both.)
- Recommended first firmware settings (`settings.h`): `DRIVE_FREQUENCY 200000` (Timer1 divider 39 = 200.0 kHz), `FILTER_FREQUENCY_REGISTER 0x1E` (206 kHz BPF; also try `0x1D` = 196.8 kHz), `NUM_SAMPLES 1800` (Uno max, about 17 m), `BLINDZONE_SAMPLE_END 100`, `THRESHOLD_VALUE 0x1F` (1.0 V), `USE_DEPTH_OVERRIDE 1`.
- In `echo_interface.py`: `NUM_SAMPLES = 1800`, `SAMPLE_TIME = 13.2e-6`, `SPEED_OF_SOUND = 1440` in water (343 in air). For the ESP32 path, `SAMPLE_TIME = 12.0e-6`.
- Speed of sound vs temperature: about 1426 m/s at 5 °C, 1447 at 10, 1466 at 15, 1482 at 20.
- Uno rate is about 9 pings/s (24 ms capture, 72 ms serial, 10 ms delay). The Uno can also make 195.1 and 205.1 kHz; try all three and keep the brightest bottom.
- Logic levels at 3.3 V: input-high threshold is 0.7 × VDD = 2.3 V; outputs swing to 3.3 V. VOUT is scaled to 3.3 V. The ESP32-S3 ADC at 12 dB attenuation reads about 0–3.1 V, guaranteed only to 2.9 V. Strong echoes may clip, which is acceptable for depth. Lower the log-amp slope (register 0x12) before adding a resistor divider.
- Burst: RMT should send exactly 16 cycles at 200 kHz, starting within 64 µs of the TOF trigger or the chip flags a pulse fault.
- BQ24074: solder the 500 mA jumper. Feed the MT3608 from LOAD (3.0–4.4 V); boosting to 20 V is an 81–85% duty cycle, under the 90% max.
- If you feed the ESP32 3V3 pin directly, do not also plug in USB until the board's back-feed path has been checked [unverified for Hosyond].
- Wi‑Fi range estimates (two-ray model: 18 dBm TX, −80 dBm target, 10 dB margin), antenna height above water to a phone at 1.5 m: about 40 m at 5 cm, 75 m at 15 cm, 105 m at 30 cm. These are estimates. Waves and a hand on the phone will make it worse.
- 14° beam footprint is about 0.25 × depth: 0.74 m at 3 m, 1.23 m at 5 m, 2.46 m at 10 m. Tilt over about 5° moves the spot. A parked bobber shows fish as short streaks, not arches; arches appear when the bobber is retrieved or drifting.
- Buoyancy: mass in grams must be less than submerged volume in cm³. Example from the plan: 250 g in a 90 mm puck floats about 4 cm deep. Keep 30–50% reserve so waves do not swamp the antenna.
- Charge time at 500 mA: about 2.5–3 h [est]. Do not charge the LiPo below 0 °C or above about 45 °C.

## Bench gotchas (short list)

- Confirm board version and which parts JLC populated before soldering.
- Continuity-check 5V, VIN, XT30 +, and J4 middle against GND before applying power. None should beep.
- Power over USB only first: LED_PWR should light and 5V should read about 5 V. Only then add the drive supply.
- If you ever wire the MT3608 straight to the J4 middle pin, remove the J4 cap, or 20 V back-feeds the Uno's VIN.
- Transducer leads: braid or black to the top pin ("GND", really OUTB); center or red to the bottom pin (SIG). If the leads look identical, try both ways in water and keep the quieter one. Keep leads under 10 cm or use coax, without grounding OUTB.
- The transducer face must touch water; trapped air kills 200 kHz.
- Close the Arduino serial monitor before starting `echo_interface.py`.
