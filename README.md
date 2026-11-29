# fishtvt

A DIY sonar fishing bobber built by Jake, Tom, and Nick — OpenEcho TUSS4470, 200 kHz transducer, Arduino Uno bring-up, then ESP32-S3 over Wi‑Fi to a Mac or phone.

Current status: see [docs/STATUS.md](docs/STATUS.md). Nick's local Arduino/Python setup is in [NICK.md](NICK.md). AI agents: read AGENTS.md first.

This repo holds project docs, firmware, apps, and hardware notes. If chat threads and memories were gone, **README + [docs/](docs/)** should be enough to pick the work back up.

Compiled 2026-11-18 (America/New_York) from the team's Google Doc, the Nov 18 build plan, purchase and decision history from this project's chats and saved memory, and the existing [fishtvt build plan Page](https://cursor.com/canvas/store-2afc4221-67aa-487c-a0a1-398a35ada87c/6d197766-a7b8-455a-9cd3-606702357b8b). Nothing here was invented. Facts that were never recorded are marked **unknown**. Estimates from the build plan are marked **[est]**.

The live Page is the same knowledge base in interactive form. The Google Doc ["Bobber Stuff"](https://docs.google.com/document/d/1AN3i5JvXJfU4TTV5cz13w_jOz5IL5zitRllV0lRUmz0/edit) was read only and was not edited.

## Current snapshot (2026-11-29)

- Hardware for the first Arduino Uno wired test is in hand, including 3 OpenEcho PCBs and 1 transducer. Shields #1 and #2 are assembled and configured for 200 kHz; the 12 V, transducer, and first-echo tests remain outstanding.
- The exact 200 kHz Uno configuration is tracked at [firmware/uno/settings.h](firmware/uno/settings.h). Nick's upstream sketch has compiled; it must be rebuilt and uploaded after correcting the filter register from the accidental 100 kHz setting to `0x1E` for 200 kHz.
- The OpenEcho desktop viewer uses a Python 3.11 virtual environment on Nick's Apple Silicon Mac. See [NICK.md](NICK.md) for a complete rebuild and launch guide.
- Battery, charging, puck, and app work are still ahead. The recommended power chain is now the Pololu S7V8F3 (3.3 V), not the original S13V10F5 (5 V).
- Repo layout: `docs/`, `firmware/uno`, `firmware/esp32s3`, `app/`, `hardware/`. Firmware and app code start here; Neumi's upstream lives at [github.com/Neumi/open_echo](https://github.com/Neumi/open_echo) (not vendored in this repo).
- ChatGPT threads were never pasted in, so anything that lived only there is not in this knowledge base.

## How to use this folder

| File | What's in it |
|---|---|
| [docs/project-and-goals.md](docs/project-and-goals.md) | What the project is, goals, and current status |
| [docs/team.md](docs/team.md) | Jake, Tom, and Nick, and what each is known to have done |
| [docs/architecture.md](docs/architecture.md) | Signal chain, boards, pin map, enclosure measurements |
| [docs/bill-of-materials.md](docs/bill-of-materials.md) | Every part: who bought it, price, link, quantity, status |
| [docs/decision-log.md](docs/decision-log.md) | Dated decisions and why they were made |
| [docs/technical-facts.md](docs/technical-facts.md) | Key numbers and the gotchas that can wreck a board |
| [docs/build-plan.md](docs/build-plan.md) | Full step-by-step plan and the phased checklist |
| [docs/open-questions.md](docs/open-questions.md) | Things to check by hand, and gaps only the team can fill |
| [docs/future-ideas.md](docs/future-ideas.md) | Later features, not in the v1 plan |
| [docs/links.md](docs/links.md) | Every known link |
| [NICK.md](NICK.md) | Nick's reproducible Arduino IDE, OpenEcho firmware, and Python 3.11 viewer setup |

## Reproduce the Uno + OpenEcho development setup

1. Install the native [Arduino IDE for macOS Apple Silicon](https://www.arduino.cc/en/software).
2. Download or clone [Neumi/open_echo](https://github.com/Neumi/open_echo) separately; do not vendor the whole upstream repository here.
3. Replace the upstream sketch's `settings.h` with [firmware/uno/settings.h](firmware/uno/settings.h).
4. Verify and upload the sketch to an Arduino Uno over USB only for the first test.
5. Use Python **3.11** to create a virtual environment and install `TUSS4470_shield_002/requirements.txt` before running `echo_interface.py`.

See [NICK.md](NICK.md) for the exact commands, virtual-environment lifecycle, Apple Silicon/Rosetta note, and recovery steps.

## Repo layout

| Path | Purpose |
|---|---|
| [docs/](docs/) | Knowledge base (this table's files) |
| [firmware/uno/](firmware/uno/) | Modified OpenEcho Uno firmware for 200 kHz bobber bring-up |
| [firmware/esp32s3/](firmware/esp32s3/) | Future ESP32-S3 Wi‑Fi port |
| [app/](app/) | Phone / desktop viewer and fishtvt-specific app code |
| [hardware/](hardware/) | Puck CAD, wiring photos, measurements |
| [NICK.md](NICK.md) | Nick's local development and recovery guide |
| [CONTRIBUTING.md](CONTRIBUTING.md) | How the three of you work in git |
