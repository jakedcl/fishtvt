# firmware/uno — Arduino Uno + OpenEcho

Bench bring-up for **OpenEcho TUSS4470 shield v002** on an **Arduino Uno** (Elegoo kit), USB to a Mac, Neumi's Python desktop viewer.

## Upstream (do not vendor here)

Clone and build from [Neumi/open_echo](https://github.com/Neumi/open_echo), path `TUSS4470_shield_002/arduino/TUSS4470_arduino/`. Their repo is open hardware / open-source sonar work by Neumi; read their README and any license or attribution notes before copying source into this tree.

This folder will hold **fishtvt-specific** changes — mainly `settings.h` for **200 kHz** and bobber blind zone — tracked in git here instead of a fork of their whole repo.

## Target `settings.h` (from [docs/build-plan.md](../../docs/build-plan.md))

After cloning upstream, edit `settings.h` approximately as follows (see build plan §4 for full context):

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

## Status

Placeholder — add the modified sketch or a submodule pointer once the first 200 kHz flash is checked in.