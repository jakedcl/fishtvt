# fishtvt

A DIY sonar fishing bobber built by Jake, Tom, and Nick — OpenEcho TUSS4470, 200 kHz transducer, Arduino Uno bring-up, then ESP32-S3 over Wi‑Fi to a Mac or phone.

Current status: see [docs/STATUS.md](docs/STATUS.md). Apple Silicon Mac setup: [docs/setup-mac.md](docs/setup-mac.md); Nick's personal notes: [NICK.md](NICK.md). AI agents: read AGENTS.md first.

This repo holds project docs, firmware, apps, and hardware notes. If chat threads and memories were gone, **README + [docs/](docs/)** should be enough to pick the work back up.

Compiled 2026-11-18 (America/New_York) from the team's Google Doc, the Nov 18 build plan, purchase and decision history from this project's chats and saved memory, and the existing [fishtvt build plan Page](https://cursor.com/canvas/store-2afc4221-67aa-487c-a0a1-398a35ada87c/6d197766-a7b8-455a-9cd3-606702357b8b). Nothing here was invented. Facts that were never recorded are marked **unknown**. Estimates from the build plan are marked **[est]**.

The live Page is the same knowledge base in interactive form. The Google Doc ["Bobber Stuff"](https://docs.google.com/document/d/1AN3i5JvXJfU4TTV5cz13w_jOz5IL5zitRllV0lRUmz0/edit) was read only and was not edited.

## Current snapshot (2026-12-05)

- Three OpenEcho shields (JLCPCB purchase minimum, not one per person) and one transducer. Plan: **one main shield**, maybe one spare/test board. **Main shield:** 12 V, 200 kHz flash, transducer, viewer streaming — end-to-end OK; needs **≥ 1 m** water for range. **Spare:** assembled, firmware + viewer on USB; 12 V/transducer ping not yet done. Third board is an unassembled extra.
- Tracked 200 kHz config: [firmware/uno/settings.h](firmware/uno/settings.h) (`FILTER_FREQUENCY_REGISTER 0x1E`).
- The OpenEcho desktop viewer needs Python 3.11 on Apple Silicon Macs — see [docs/setup-mac.md](docs/setup-mac.md) and [NICK.md](NICK.md).
- **ESP32-S3** (Hosyond N16R8) bench test **passed** (blink + Wi‑Fi softAP); shield/transducer were not connected. See [docs/build-log/2026-12-05-jake-esp32.md](docs/build-log/2026-12-05-jake-esp32.md).
- Battery, charging, puck, and app work are still ahead. For now a USB power bank is enough for testing. The recommended power chain is the Pololu S7V8F3 (3.3 V); LiPo #258, BQ24074 #4755, and the S7V8F3 are still not ordered.
- Repo layout: `docs/`, `firmware/uno`, `firmware/esp32s3`, `app/`, `hardware/`. Firmware and app code start here; Neumi's upstream lives at [github.com/Neumi/open_echo](https://github.com/Neumi/open_echo) (not vendored in this repo).
- ChatGPT threads were never pasted in, so anything that lived only there is not in this knowledge base.

## How to use this folder

| File | What's in it |
|---|---|
| [docs/project-and-goals.md](docs/project-and-goals.md) | What the project is, goals, and current status |
| [docs/team.md](docs/team.md) | Jake, Tom, and Nick, and what each is known to have done |
| [docs/architecture.md](docs/architecture.md) | Signal chain, boards, pin map, enclosure measurements |
| [docs/bill-of-materials.md](docs/bill-of-materials.md) | Every part: who bought it, price, link, quantity, status |
| [hardware/inventory.md](hardware/inventory.md) | Elegoo Most Complete starter kit contents (first wave) |
| [docs/decision-log.md](docs/decision-log.md) | Dated decisions and why they were made |
| [docs/technical-facts.md](docs/technical-facts.md) | Key numbers and the gotchas that can wreck a board |
| [docs/build-plan.md](docs/build-plan.md) | Full step-by-step plan and the phased checklist |
| [docs/open-questions.md](docs/open-questions.md) | Things to check by hand, and gaps only the team can fill |
| [docs/future-ideas.md](docs/future-ideas.md) | Later features, not in the v1 plan |
| [docs/links.md](docs/links.md) | Every known link |
| [docs/setup-mac.md](docs/setup-mac.md) | Arduino IDE, firmware, and Python 3.11 viewer on Apple Silicon Mac |
| [NICK.md](NICK.md) | Nick's reproducible Arduino IDE, OpenEcho firmware, and Python 3.11 viewer setup |

## Reproduce the Uno + OpenEcho development setup

1. Install the native [Arduino IDE for macOS Apple Silicon](https://www.arduino.cc/en/software).
2. Download or clone [Neumi/open_echo](https://github.com/Neumi/open_echo) separately; do not vendor the whole upstream repository here.
3. Replace the upstream sketch's `settings.h` with [firmware/uno/settings.h](firmware/uno/settings.h).
4. Verify and upload the sketch to an Arduino Uno over USB only for the first test.
5. Use Python **3.11** to create a virtual environment and install `TUSS4470_shield_002/requirements.txt` before running `echo_interface.py`.
6. For `app/sonar_check.py`, also `pip install -r requirements.txt` from this repo root.

See [docs/setup-mac.md](docs/setup-mac.md) for commands, `venv` vs `uv`, Rosetta, and SRAM notes; see [NICK.md](NICK.md) for Nick's machine-specific steps.

## Repo layout

| Path | Purpose |
|---|---|
| [docs/](docs/) | Knowledge base (this table's files) |
| [firmware/uno/](firmware/uno/) | Modified OpenEcho Uno firmware for 200 kHz bobber bring-up |
| [firmware/esp32/](firmware/esp32/) | ESP32-S3 OpenEcho firmware (compiles; untested on hardware) |
| [firmware/esp32s3/](firmware/esp32s3/) | Original ESP32-S3 port spec notes |
| [firmware/esp32-tests/](firmware/esp32-tests/) | ESP32-S3 blink and Wi‑Fi board checks (no shield) |
| [app/](app/) | Phone / desktop viewer and fishtvt-specific app code |
| [hardware/](hardware/) | Puck CAD, wiring photos, measurements, [inventory.md](hardware/inventory.md) |
| [docs/setup-mac.md](docs/setup-mac.md) | Mac bench setup (Arduino + viewer) |
| [NICK.md](NICK.md) | Nick's local development and recovery guide |
| [CONTRIBUTING.md](CONTRIBUTING.md) | How the three of you work in git |
