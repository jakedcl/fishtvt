# macOS setup — Arduino Uno + OpenEcho viewer (Apple Silicon)

Quick reference for Jake (M3), Nick (M5), or any Apple Silicon Mac bringing up the OpenEcho TUSS4470 shield over USB.

Nick's personal setup notes: [NICK.md](../NICK.md).

## Repositories

- Team: [jakedcl/fishtvt](https://github.com/jakedcl/fishtvt) — tracked [firmware/uno/settings.h](../firmware/uno/settings.h) (200 kHz bobber config).
- Upstream firmware and viewer: [Neumi/open_echo](https://github.com/Neumi/open_echo) — clone or download separately; do not vendor into fishtvt.
- [Arduino IDE](https://www.arduino.cc/en/software) — **macOS Apple Silicon**.

Set `OPEN_ECHO` to your clone, e.g. `~/path/to/open_echo-main`.

## Flash firmware (Arduino IDE)

Open the upstream sketch:

```text
~/path/to/open_echo-main/TUSS4470_shield_002/arduino/TUSS4470_arduino/TUSS4470_arduino.ino
```

Copy [firmware/uno/settings.h](../firmware/uno/settings.h) beside that `.ino`, replacing upstream `settings.h`.

1. Board: **Arduino Uno**.
2. **Verify** (no USB required).
3. For first upload: USB only, pick the Uno serial port, **Upload**. Leave XT30, barrel, and transducer off until [build-plan.md](build-plan.md) staging says otherwise.

The Uno build uses **1,800 samples** (~2,007 / 2,048 SRAM bytes used, **41 bytes free**). That is the upstream maximum and can be unstable. If captures are flaky, lower `NUM_SAMPLES` in **both** `settings.h` and the OpenEcho Python viewer.

### Rosetta (`bad CPU type in executable`)

The AVR toolchain Arduino installs for Uno is still x86. On Apple Silicon, run once:

```bash
softwareupdate --install-rosetta
```

Quit and reopen Arduino IDE.

## Python 3.11 viewer

OpenEcho's desktop app needs **Python 3.11** (3.12+ breaks `qdarktheme` on current requirements).

```bash
cd ~/path/to/open_echo-main/TUSS4470_shield_002
brew install python@3.11   # once
```

### Option A — `venv` (Nick's path)

```bash
/opt/homebrew/bin/python3.11 -m venv venv311
source venv311/bin/activate
python -m pip install --upgrade pip
python -m pip install -r requirements.txt
python echo_interface.py
```

### Option B — `uv` (Jake's path)

```bash
brew install uv   # once
uv venv --python 3.11 venv
source venv/bin/activate
uv pip install -r requirements.txt
python echo_interface.py
```

**Serial port:** close Arduino **Serial Monitor** before the viewer — only one process can open the port. Pick `/dev/cu.usbserial...` or `/dev/cu.usbmodem...` and **Connect**.

**NUM_SAMPLES** in the viewer must match `NUM_SAMPLES` in `settings.h` (currently **1800**).

```bash
deactivate   # leave the venv
```

To rebuild a broken env, create a fresh directory name; do not reuse a Python 3.12+ venv.

## Headless capture (no GUI)

From the same venv, with the Uno streaming and **no** OpenEcho viewer (or Serial Monitor) on the port:

```bash
cd ~/path/to/fishtvt
python -m pip install -r requirements.txt
python app/sonar_check.py --seconds 5 --save tub.npy
python app/sonar_check.py --compare air.npy tub.npy
```

[sonar_check.py](../app/sonar_check.py): **250000** baud, XOR checksum per frame, ringdown / noise floor / peaks after sample 100, `--save` / `--compare`. Dependencies are in the repo-root [requirements.txt](../requirements.txt) (`pyserial`, `numpy`).

## Flash with arduino-cli (optional)

```bash
brew install arduino-cli
arduino-cli core update-index && arduino-cli core install arduino:avr
# In upstream TUSS4470_arduino dir with fishtvt settings.h copied in:
arduino-cli compile --fqbn arduino:avr:uno .
arduino-cli upload -p /dev/cu.usbmodem114101 --fqbn arduino:avr:uno .
```