# Project and goals

## What it is

fishtvt (the GitHub repo README is titled `tvtfinder`) is a DIY sonar fish-finder bobber, or puck, being built by Jake with friends Tom and Nick.

The idea: a waterproof transducer sits in the water and is driven by Neumi's OpenEcho TUSS4470 board. The board generates the sonar pulse, listens for the echo, and amplifies it. A microcontroller samples that envelope and, once the design moves off the bench, sends it over Wi‑Fi to a Mac or phone. From there the work is software: a depth display, and later fish marks.

The team is using OpenEcho so they do not have to design the analog driver circuit themselves. The first hardware test is wired, stacked on an Arduino Uno from the Elegoo starter kit, using Neumi's firmware and Python viewer. The product microcontroller is an ESP32-S3, chosen for Wi‑Fi and because wiring and porting it is part of the learning project.

Repo: [https://github.com/jakedcl/fishtvt](https://github.com/jakedcl/fishtvt)

Working project doc (read-only reference): Google Doc ["Bobber Stuff"](https://docs.google.com/document/d/1AN3i5JvXJfU4TTV5cz13w_jOz5IL5zitRllV0lRUmz0/edit), one tab titled "Purchase".

## Goals

Recorded goals, in the order the team has planned them:

1. Get first echoes on the Arduino Uno, on the bench (air, then a tub, then a known depth).
2. Drive the transducer at about 20 V with an MT3608 and confirm range and settings at 200 kHz.
3. Port the driver to the ESP32-S3 and stream the same UDP frame Neumi's viewers already understand, then a phone page served by the ESP32.
4. Build a battery and charging system that can live in a sealed puck, with a workable runtime (about 7 hours is the current estimate on the recommended 3.3 V chain).
5. Package it as a self-righting, waterproof bobber with the transducer face in the water, an antenna above the waterline, and a way to clip a fishing line.
6. Ship a usable phone UI: depth, a waterfall, later fish marks, and recorded sessions.

Stretch ideas (not v1) are listed in [future-ideas.md](future-ideas.md).

## Current status (2026-11-18, America/New_York)

- First-wave parts (ESP32-S3 3-pack, 3 OpenEcho PCBs, 1 transducer, YIHUA soldering station, Elegoo Most Complete starter kit) had arrived by 2026-10-12.
- Arduino-test add-ons (stacking headers, screw terminals, jumper caps, XT30 pigtails, 12 V supply, MT3608, AstroAI AM33D multimeter) were ordered by Jake's dad around 2026-10-16 and had arrived by 2026-11-18.
- Battery, charging, regulator (now recommended: S7V8F3), and charging-port parts are not recorded as ordered.
- The Nov 18 build plan's phased checklist has phases 0–8 all unchecked, with the note: "parts for phases 0–4 are in hand. Nothing below is done yet."
- A shared journal note dated 2026-10-30 said "parts ordered and soldering begun, research stage only." That conflicts with the Nov 18 checklist. Treat soldering status as **unconfirmed**; see [open-questions.md](open-questions.md).
- The repo has no application or firmware code yet. An `AGENTS.md` was added later for agent setup. The README is still just `# tvtfinder`.
