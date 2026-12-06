# ESP32-S3 Backup and Restore Guide

This guide explains how to create, verify, rename, and restore a complete ESP32-S3 flash backup using macOS.

A full-flash image can contain the bootloader, partition table, application firmware, filesystems, and saved settings. It does not include the chip's internal ROM or eFuses.

## Requirements

- ESP32-S3 board
- Data-capable USB cable
- Mac with Terminal
- Python 3
- Espressif `esptool`

Check Python and install `esptool`:

```bash
python3 --version
python3 -m pip install --upgrade esptool
python3 -m esptool version
```

If Python refuses a system-wide installation, use a virtual environment:

```bash
python3 -m venv "$HOME/.venvs/esptool"
source "$HOME/.venvs/esptool/bin/activate"
python3 -m pip install --upgrade esptool
```

Run the remaining commands in that Terminal session.

## 1. Choose a backup folder

```bash
mkdir -p "$HOME/Desktop/ESP32_Backups"
cd "$HOME/Desktop/ESP32_Backups"
pwd
```

A filename without a full path is saved in the directory printed by `pwd`.

## 2. Find the serial port

Connect the board, wait a few seconds, and run:

```bash
ls /dev/cu.*
```

The ESP port commonly contains `usbmodem`, `usbserial`, `wchusbserial`, or `SLAB_USBtoUART`. Ignore `Bluetooth-Incoming-Port` and `debug-console`.

If uncertain, run the command with the board disconnected and again after connecting it. The new entry is normally the board. The port can change after reconnecting or entering download mode.

Replace `/dev/cu.usbmodem101` in every example below with the port currently shown on your Mac.

## 3. Enter download mode if needed

If `esptool` cannot connect:

1. Close serial monitors and other programs using the port.
2. Hold **BOOT**, **IO0**, or **GPIO0**.
3. Press and release **RESET/RST** while holding BOOT.
4. Wait one second and release BOOT.
5. Check the port again with `ls /dev/cu.*`.

If there is no RESET button, disconnect USB, hold BOOT, reconnect USB, wait two seconds, and release BOOT.

## 4. Identify the connected chip

This optional check confirms that `esptool` can communicate with the board and identifies the ESP family:

```bash
python3 -m esptool --port /dev/cu.usbmodem101 chip-id
```

On an ESP32-S3, expected output includes detection of an `ESP32-S3` and may include this warning:

```text
WARNING: ESP32-S3 has no chip ID. Reading MAC address instead.
```

This is normal. The ESP32-S3 does not expose the legacy numeric chip ID, so `esptool` reports its MAC address instead. This is useful as a connection test, but neither a numeric chip ID nor the MAC address is required to create or restore a backup.

## 5. Determine the flash capacity

```bash
python3 -m esptool --port /dev/cu.usbmodem101 flash-id
```

Use the complete reported capacity when making the backup:

| Capacity | Exact bytes | Size argument |
|---|---:|---:|
| 4 MB | 4,194,304 | `0x400000` |
| 8 MB | 8,388,608 | `0x800000` |
| 16 MB | 16,777,216 | `0x1000000` |
| 32 MB | 33,554,432 | `0x2000000` |

Use the numeric size argument, not text such as `16MB`.

## 6. Create the backup

Use a single-line command to avoid copied backslashes or trailing-space problems.

Example for a 16 MB board:

```bash
python3 -m esptool --port /dev/cu.usbmodem101 read-flash 0x0 0x1000000 esp32s3-backup.bin
```

- `0x0` starts at the beginning of flash.
- `0x1000000` reads the complete 16 MB capacity.
- `esp32s3-backup.bin` is the output file.

For another capacity, use the corresponding size argument from the table. Do not disconnect power during the read.

## 7. Verify the backup

Confirm the file exists and check its exact size:

```bash
ls -lh esp32s3-backup.bin
stat -f %z esp32s3-backup.bin
```

For 16 MB, the exact result must be:

```text
16777216
```

Generate and save a SHA-256 fingerprint:

```bash
shasum -a 256 esp32s3-backup.bin
shasum -a 256 esp32s3-backup.bin > SHA256SUMS.txt
```

SHA-256 detects later changes or corruption. Check it later with:

```bash
shasum -a 256 -c SHA256SUMS.txt
```

Expected output:

```text
esp32s3-backup.bin: OK
```

The size confirms the expected length; the checksum confirms the saved bytes have not changed. Neither alone proves the initial device read was perfect.

### Optional stronger verification

Read the entire board again under a second filename. For a 16 MB board:

```bash
python3 -m esptool --port /dev/cu.usbmodem101 read-flash 0x0 0x1000000 esp32s3-verification-read.bin
cmp esp32s3-backup.bin esp32s3-verification-read.bin
```

No output from `cmp` means the two reads are identical. Their hashes should also match:

```bash
shasum -a 256 esp32s3-backup.bin esp32s3-verification-read.bin
```

Use the appropriate size argument for boards that are not 16 MB.

## Rename a backup

The file may have any name. Keeping `.bin` makes its purpose clear:

```bash
mv esp32s3-backup.bin esp32s3-board-a-original.bin
```

Renaming does not change its SHA-256, but the checksum record contains the filename. Regenerate it after renaming:

```bash
shasum -a 256 esp32s3-board-a-original.bin > SHA256SUMS.txt
```

Keep another copy on separate trusted storage.

## Back up multiple boards

Even identical board models can contain different saved settings or data. Make and clearly label one backup per physical board:

```text
esp32s3-factory-backup_A.bin
esp32s3-factory-backup_B.bin
```

Finder may hide the `.bin` extension. In Terminal, use `ls -lh *.bin` to see the complete filenames. If the files truly have no `.bin` extension, omit `.bin` from the commands below.

There are two separate questions to answer:

1. Is each backup the correct complete size?
2. Are the backup files identical to each other?

### Open the backup folder

```bash
cd "$HOME/Desktop/ESP32_Backups"
ls -lh *.bin
```

The second command displays the names of all `.bin` files in that folder.

### Test 1: Check that every backup is complete

```bash
stat -f "%N: %z bytes" *.bin
```

For 16 MB boards, each backup should report exactly:

```text
filename.bin: 16777216 bytes
```

The correct size confirms that the file contains the expected 16 MB. For another flash capacity, compare the result with the capacity table earlier in this guide.

### Test 2: Check whether two backups are identical

Use the two actual filenames:

```bash
cmp esp32s3-factory-backup_A.bin esp32s3-factory-backup_B.bin
```

- If nothing appears and Terminal returns to the prompt, the two files are completely identical.
- If Terminal reports that the files differ, their contents are different.

`cmp` is the simplest direct comparison of two files.

### Display and compare all fingerprints

Calculate a SHA-256 fingerprint for every `.bin` file:

```bash
shasum -a 256 *.bin
```

Example:

```text
aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa  esp32s3-factory-backup_A.bin
aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa  esp32s3-factory-backup_B.bin
```

Look at the long 64-character value at the beginning of each line:

- Matching values mean the files are identical.
- Different values mean the files contain different data.

Different backups are not necessarily bad. Identical ESP32-S3 boards may contain different settings, calibration data, saved files, or firmware.

### Save the fingerprints

Save fingerprints for all `.bin` files:

```bash
shasum -a 256 *.bin > SHA256SUMS.txt
```

The `>` saves the results into `SHA256SUMS.txt`, so a successful command normally prints nothing. Read the saved list with:

```bash
cat SHA256SUMS.txt
```

Verify later that the files have not changed:

```bash
shasum -a 256 -c SHA256SUMS.txt
```

Expected output when nothing has changed:

```text
esp32s3-factory-backup_A.bin: OK
esp32s3-factory-backup_B.bin: OK
```

- `OK` means the file still matches its saved fingerprint.
- `FAILED` means the file changed, was corrupted, or was replaced.
- A missing-file error means the file was moved, renamed, or deleted.

Remember the distinction:

- The size test confirms that each backup contains the expected number of bytes.
- `cmp` or matching SHA-256 values confirms that two backups contain exactly the same data.
- `OK` confirms that one file has not changed since its fingerprint was saved; it does not by itself say whether two different board backups are identical.

## Restore a full backup

Restoring replaces the current bootloader, partition table, firmware, filesystems, and saved flash settings. Prefer restoring each image to its original physical board.

1. Connect the board and find its current port.
2. Enter download mode if necessary.
3. Confirm the backup's exact size and checksum.
4. Substitute the current port and actual filename below.

```bash
python3 -m esptool --port /dev/cu.usbmodem101 write-flash 0x0 esp32s3-backup.bin
```

Do not disconnect power during the write. `esptool` verifies the transferred data during a successful write. Press RESET or reconnect power afterward.

A separate erase is normally unnecessary before a complete full-flash restore. Do not use `erase-flash` without a specific reason and a verified backup.

## Common errors

### `Failed to connect ... No serial data received`

- Follow the BOOT/RESET procedure.
- Close programs using the port.
- Check whether the port name changed.
- Try another data-capable cable or USB port.
- If needed, hold BOOT while starting the command.

### `No such file or directory: /dev/cu.usbmodem...`

Run `ls /dev/cu.*` and use the current port.

### `Invalid value for 'SIZE': '16MB' is not a valid integer`

Use `0x1000000` for a 16 MB device, or the correct numeric value from the table.

### `ESP32-S3 has no chip ID. Reading MAC address instead.`

This is expected and is not an error.

### Permission denied or port busy

Close all serial monitors and `screen` sessions, then reconnect the board. Do not run multiple `esptool` commands simultaneously.

### Backup is smaller than the expected capacity

The read was incomplete or used the wrong size. Repeat the full read and verify its exact byte count and checksum.

### Board does not boot after restoration

- Confirm the image began at address `0x0` and covered the complete flash.
- Confirm it was restored at address `0x0`.
- Press RESET or power-cycle the board.
- Prefer the original physical board.
- Flash encryption or secure boot can prevent an image from working on another board.

## Preserve these items

Keep together:

1. Full `.bin` image
2. `SHA256SUMS.txt`
3. This guide
4. Board model and flash capacity
5. A physical-board label when managing multiple devices

The serial-port name does not need to be recorded because it can change.
