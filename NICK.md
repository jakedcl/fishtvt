# Nick's local setup

Personal quick reference for the Arduino Uno + OpenEcho TUSS4470 shield bring-up on Nick's Apple Silicon Mac.

## Source repositories

- Team repository: [jakedcl/fishtvt](https://github.com/jakedcl/fishtvt)
- Upstream shield firmware and viewer: [Neumi/open_echo](https://github.com/Neumi/open_echo)
- Arduino IDE download: [Arduino Software](https://www.arduino.cc/en/software) — choose **macOS Apple Silicon**.

OpenEcho stays in a separate clone/download. The team repository tracks only fishtvt-specific files such as [firmware/uno/settings.h](firmware/uno/settings.h).

## Arduino firmware

Open the upstream sketch:

```text
open_echo-main/TUSS4470_shield_002/arduino/TUSS4470_arduino/TUSS4470_arduino.ino
```

Before compiling, place the tracked [firmware/uno/settings.h](firmware/uno/settings.h) beside that `.ino`, replacing the upstream `settings.h`. The tracked configuration is for the 200 kHz transducer.

In Arduino IDE:

1. Select **Arduino Uno**.
2. Click **Verify**; no board connection is required.
3. For upload, connect USB only, select the Uno's serial port, and click **Upload**.
4. Leave XT30, barrel power, and the transducer disconnected for the first upload and serial test.

The Uno build intentionally uses 1,800 samples and currently reports 2,007 of 2,048 SRAM bytes used, leaving 41 bytes. This is the upstream Uno maximum and may be unstable; if sample count changes, update the Python viewer to the same value.

### Apple Silicon compiler support

The Arduino AVR compiler currently installed for the Uno is Intel-only. If Arduino reports `bad CPU type in executable`, install Apple's Rosetta compatibility component once:

```bash
softwareupdate --install-rosetta
```

Then quit and reopen Arduino IDE.

## Python 3.11 viewer environment

The OpenEcho desktop viewer imports `qdarktheme`. Its current compatible release requires Python earlier than 3.12, so use Python 3.11 rather than Nick's system Python 3.15.

### Create it from scratch

Install Python 3.11 once:

```bash
brew install python@3.11
```

Create the isolated environment and install OpenEcho's requirements:

```bash
cd /Users/nickf/Desktop/open_echo-main/TUSS4470_shield_002
/opt/homebrew/bin/python3.11 -m venv venv311
source venv311/bin/activate
python -m pip install --upgrade pip
python -m pip install -r requirements.txt
```

The environment is stored in `venv311/`. Packages only need to be installed once.

### Enter the environment and run the viewer

```bash
cd /Users/nickf/Desktop/open_echo-main/TUSS4470_shield_002
source venv311/bin/activate
python echo_interface.py
```

Close Arduino Serial Monitor before connecting the viewer because only one program can own the serial port. In the viewer, select the Uno's `/dev/cu.usbserial...` or `/dev/cu.usbmodem...` port and click **Connect**.

### Leave the environment

```bash
deactivate
```

Closing Terminal also exits that shell session, but does not delete `venv311`.

### Rebuild a broken environment

Do not reuse the Python 3.15 `venv`. Create a fresh environment with a new name:

```bash
cd /Users/nickf/Desktop/open_echo-main/TUSS4470_shield_002
/opt/homebrew/bin/python3.11 -m venv venv311-new
source venv311-new/bin/activate
python -m pip install --upgrade pip
python -m pip install -r requirements.txt
python echo_interface.py
```

Once the replacement works, the old environment can be removed separately.

## Current boundary

USB upload and desktop viewing are software/communication tests. They do not prove the transducer path works. Do not add 12 V or connect the transducer until the unpowered wiring checks, J4 position, supply polarity, and staged power test in [docs/build-plan.md](docs/build-plan.md) are complete.
