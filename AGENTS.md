# AGENTS.md — fishtvt

This repo is the source of truth. Chat history is not.

## How Jake and Nick work in this repo

- **Never push to `main`.** Always work on a branch and open a pull request. **Jake merges.**
- Branch names: `jake/…` or `nick/…` (cloud agents use the same prefixes), e.g. `jake/tub-range-test`, `nick/spare-12v-ping`.
- **Never delete or rewrite [NICK.md](NICK.md).** That file is Nick's personal setup notes.
- **Hardware and wiring:** Do not change physical assembly, jumpers, J4 position, power staging, or transducer leads without **asking Jake first** (including swapping brown/blue to compare noise).
- If facts or Next changed, update [docs/STATUS.md](docs/STATUS.md) in the **same PR** as the work. Keep STATUS short: current truth and Next only, small edits. Session details go in `docs/build-log/YYYY-MM-DD-<name>.md`. Do not leave new facts only in a chat.

## Before any work

1. Read [docs/STATUS.md](docs/STATUS.md). It is the current state of the project. There is one **main shield** and maybe a spare/test board — not one shield per person.
2. For Apple Silicon Mac bench setup (Arduino + OpenEcho viewer), see [docs/setup-mac.md](docs/setup-mac.md). Nick's personal setup notes: [NICK.md](NICK.md).
3. Open only the other docs you need from the map in [docs/README.md](docs/README.md) (decisions, technical facts, build plan, open questions, BOM, architecture).

Upstream firmware reference: [Neumi/open_echo](https://github.com/Neumi/open_echo) (clone separately; do not vendor the whole repo into fishtvt).

## After any work

Follow the STATUS and build-log rule above, and update any other doc you made stale.

## Code locations

- `firmware/uno/` — Arduino Uno + OpenEcho bring-up
- `firmware/esp32/` — ESP32-S3 OpenEcho firmware (`fishtvt_esp32`; untested on hardware)
- `firmware/esp32s3/` — original ESP32-S3 port spec notes
- `firmware/esp32-tests/` — ESP32-S3 blink and Wi‑Fi board checks (no shield)
- `app/` — viewers and phone UI
- `hardware/` — puck, wiring, photos, [inventory.md](hardware/inventory.md) (workbench parts)
- `captures/` — local sonar `.npy` files (gitignored; see [captures/README.md](captures/README.md))

Contributing workflow: [CONTRIBUTING.md](CONTRIBUTING.md).
