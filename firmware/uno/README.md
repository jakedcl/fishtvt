# firmware/uno — Arduino Uno + OpenEcho

Bench bring-up for **OpenEcho TUSS4470 shield v002** on an **Arduino Uno** (Elegoo kit), USB to a Mac, Neumi's Python desktop viewer.

## Upstream (do not vendor here)

Clone and build from [Neumi/open_echo](https://github.com/Neumi/open_echo), path `TUSS4470_shield_002/arduino/TUSS4470_arduino/`. Their repo is open hardware / open-source sonar work by Neumi; read their README and any license or attribution notes before copying source into this tree.

This folder holds **fishtvt-specific** changes — currently [settings.h](settings.h) for **200 kHz** and the bobber blind zone — tracked here instead of copying the whole upstream repository.

## Tracked `settings.h`

After cloning upstream, copy this folder's [settings.h](settings.h) beside `TUSS4470_arduino.ino`, replacing the upstream file. Its active configuration is:

```c
#define DRIVE_FREQUENCY 200000
#define FILTER_FREQUENCY_REGISTER 0x1E
#define NUM_SAMPLES 1800
#define BLINDZONE_SAMPLE_END 100
#define THRESHOLD_VALUE 0x1F
#define USE_DEPTH_OVERRIDE 1
```

Shield jumpers: **cFLT 200 kHz** + **cINN 200 kHz**; J4 **VDRV–VIN** for first light, then **XT30–VDRV** with MT3608.

## Tooling

```bash
brew install arduino-cli uv
arduino-cli core update-index && arduino-cli core install arduino:avr
```

Python viewer: **Python 3.11** only (3.12+ breaks Neumi's desktop app). See [docs/build-plan.md](../../docs/build-plan.md) §4.

For the reproducible Mac setup and viewer commands, see [NICK.md](../../NICK.md).

## Status

The 200 kHz settings are tracked. A compile completed on Nick's Mac. On 2026-11-29 shield #1 was flashed from Jake's Mac with `arduino-cli compile --fqbn arduino:avr:uno .` then `arduino-cli upload -p /dev/cu.usbmodem114101 --fqbn arduino:avr:uno .` (2,007/2,048 bytes SRAM). It passed 12 V and a first functional ping; see [docs/build-log/2026-11-29-jake.md](../../docs/build-log/2026-11-29-jake.md).
