# app — viewers and phone UI

## v0 (no fishtvt code)

Use Neumi's tools from [open_echo](https://github.com/Neumi/open_echo): `echo_interface.py` (desktop) and `web/` (browser). Point them at serial (Uno) or UDP (ESP32 when ready). See [docs/build-plan.md](../docs/build-plan.md) §4 and §8.

## v1+ (this folder)

Planned: phone page served by the ESP32 at `http://192.168.4.1` — waterfall, depth, record/replay. Product notes in [docs/future-ideas.md](../docs/future-ideas.md) and build plan §8.

## Status

Empty — add packages or subfolders when you start the fishtvt-specific UI.