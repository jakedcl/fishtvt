# AGENTS.md — fishtvt

This repo is the source of truth. Chat history is not.

## Before any work

1. Read [docs/STATUS.md](docs/STATUS.md). It is the current state of the project. There is one **main shield** and maybe a spare/test board — not one shield per person.
2. For Apple Silicon Mac bench setup (Arduino + OpenEcho viewer), see [docs/setup-mac.md](docs/setup-mac.md). Nick's personal setup notes: [NICK.md](NICK.md).
3. Open only the other docs you need from the map in [docs/README.md](docs/README.md) (decisions, technical facts, build plan, open questions, BOM, architecture).

Upstream firmware reference: [Neumi/open_echo](https://github.com/Neumi/open_echo) (clone separately; do not vendor the whole repo into fishtvt).

**Hardware and wiring:** Do not change physical assembly, jumpers, J4 position, power staging, or transducer leads without **asking Jake first** (including swapping brown/blue to compare noise).

## After any work

In the same change, update [docs/STATUS.md](docs/STATUS.md) so it is still true, plus any other doc you made stale. If a bench or build session happened, add a page under [docs/build-log/](docs/build-log/). Do not leave new facts only in a chat.

## Code locations

- `firmware/uno/` — Arduino Uno + OpenEcho bring-up
- `firmware/esp32s3/` — ESP32-S3 port (future)
- `app/` — viewers and phone UI
- `hardware/` — puck, wiring, photos, [inventory.md](hardware/inventory.md) (workbench parts)

Contributing workflow: [CONTRIBUTING.md](CONTRIBUTING.md).
