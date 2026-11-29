# fishtvt

A DIY sonar fishing bobber built by Jake, Tom, and Nick — OpenEcho TUSS4470, 200 kHz transducer, Arduino Uno bring-up, then ESP32-S3 over Wi‑Fi to a Mac or phone.

Current status: see [docs/STATUS.md](docs/STATUS.md). AI agents: read AGENTS.md first.

This repo holds project docs, firmware, apps, and hardware notes. If chat threads and memories were gone, **README + [docs/](docs/)** should be enough to pick the work back up.

Compiled 2026-11-18 (America/New_York) from the team's Google Doc, the Nov 18 build plan, purchase and decision history from this project's chats and saved memory, and the existing [fishtvt build plan Page](https://cursor.com/canvas/store-2afc4221-67aa-487c-a0a1-398a35ada87c/6d197766-a7b8-455a-9cd3-606702357b8b). Nothing here was invented. Facts that were never recorded are marked **unknown**. Estimates from the build plan are marked **[est]**.

The live Page is the same knowledge base in interactive form. The Google Doc ["Bobber Stuff"](https://docs.google.com/document/d/1AN3i5JvXJfU4TTV5cz13w_jOz5IL5zitRllV0lRUmz0/edit) was read only and was not edited.

## Current snapshot (2026-11-18)

- Hardware for the first Arduino Uno wired test is in hand, including 3 OpenEcho PCBs and 1 transducer. Assembly and first-echo bring-up have not been checked off.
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

## Repo layout

| Path | Purpose |
|---|---|
| [docs/](docs/) | Knowledge base (this table's files) |
| [firmware/uno/](firmware/uno/) | Modified OpenEcho Uno firmware for 200 kHz bobber bring-up |
| [firmware/esp32s3/](firmware/esp32s3/) | Future ESP32-S3 Wi‑Fi port |
| [app/](app/) | Phone / desktop viewer and fishtvt-specific app code |
| [hardware/](hardware/) | Puck CAD, wiring photos, measurements |
| [CONTRIBUTING.md](CONTRIBUTING.md) | How the three of you work in git |
