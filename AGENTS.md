# AGENTS.md — fishtvt

Agents working in this repo should start here:

1. Read [README.md](README.md) for project snapshot, repo layout, and links into the knowledge base.
2. Use [docs/](docs/) for specs, BOM, build plan, decisions, and bench gotchas — especially [docs/build-plan.md](docs/build-plan.md) for phased work and [docs/technical-facts.md](docs/technical-facts.md) for settings that must not be wrong.

Upstream firmware reference: [Neumi/open_echo](https://github.com/Neumi/open_echo) (clone separately; do not vendor the whole repo into fishtvt).

Code locations:

- `firmware/uno/` — Arduino Uno + OpenEcho bring-up
- `firmware/esp32s3/` — ESP32-S3 port (future)
- `app/` — viewers and phone UI
- `hardware/` — puck, wiring, photos

Contributing workflow: [CONTRIBUTING.md](CONTRIBUTING.md).