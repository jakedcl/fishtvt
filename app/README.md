# app — viewers and phone UI

## v0 (no fishtvt code)

Use Neumi's tools from [open_echo](https://github.com/Neumi/open_echo): `echo_interface.py` (desktop) and `web/` (browser). Point them at serial (Uno) or UDP (ESP32 when ready). See [docs/build-plan.md](../docs/build-plan.md) §4 and §8.

## v1+ (this folder)

Planned: phone page served by the ESP32 at `http://192.168.4.1` — waterfall, depth, record/replay. Product notes in [docs/future-ideas.md](../docs/future-ideas.md) and build plan §8.

## Tools

- [sonar_check.py](sonar_check.py) — headless capture/check over USB. It decodes frames, checks checksums, and prints ringdown, noise floor and peaks. It can save and compare captures (e.g., air vs. water). Install deps from the repo root with `pip install -r requirements.txt`, then run it in the open_echo Python 3.11 venv: `python sonar_check.py --seconds 5 --save air.npy`, then `--compare air.npy water.npy`. Close the OpenEcho viewer first.

## Status

No fishtvt UI yet; only the check tool above.