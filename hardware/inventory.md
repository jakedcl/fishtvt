# Elegoo Most Complete starter kit — contents

This is the **same** [ELEGOO Most Complete starter kit](../docs/bill-of-materials.md) the team already had (**arrived by 2026-10-12**, shipped to Tom). There was **no** separate purchase on 2026-11-29; this page inventories what is in that box.

**Product path:** wired **Uno** bring-up with OpenEcho, then **Hosyond ESP32-S3 N16R8** (3-pack, already owned) per [docs/build-plan.md](../docs/build-plan.md). The **Mega 2560** in the kit is a **bonus board**, not on the plan and not a substitute for either step.

## Controller / prototyping

- **Arduino Uno R3** — used for current OpenEcho shield tests
- **Arduino Mega 2560 R3** (bonus, **not on plan**) — ATmega2560, 5 V, 16 MHz; 256 KB flash, 8 KB SRAM, 4 KB EEPROM; 54 digital I/O (15 PWM), 16 analog, 4 hardware serial ports
- Uno/Mega prototype expansion shield with mini breadboard (kit may ship Mega-style shield; same role)
- 830-point solderless breadboard
- Breadboard power module (3.3 V / 5 V)
- USB A→B cable
- 65× M–M jumper wires; 20× F–M Dupont jumpers
- 9 V 1 A wall adapter; 9 V battery + snap lead

## Sensors / inputs

- GY-521 (MPU-6050 accelerometer + gyro, I2C)
- HC-SR501 PIR motion
- HC-SR04 ultrasonic (air ranging only)
- DHT11 temperature / humidity
- Sound sensor module
- Water-level sensor (analog)
- 2× photoresistors; thermistor
- Ball tilt switch; joystick; rotary encoder
- 4×4 membrane keypad; 5× tactile buttons
- 2× 10 kΩ potentiometers
- IR remote + IR receiver

## RFID / time

- RC522 RFID (13.56 MHz, 3.3 V, SPI) + card + key fob
- DS1307 real-time clock (I2C)

## Displays / LEDs

- LCD1602 (parallel; header soldered on module)
- MAX7219 8×8 LED matrix
- 1-digit and 4-digit 7-segment displays
- 5 each: red, yellow, blue, green, white LEDs; 2× RGB LEDs

## Motors / sound

- SG90 servo; 28BYJ-48 stepper + ULN2003 driver
- Brushed DC motor 3–6 V + fan blade; L293D motor driver
- 5 V relay; active buzzer; passive buzzer

## Discretes

- 74HC595 shift register
- 5× PN2222; 5× S8050; 5× rectifier diodes
- 2× 100 µF, 2× 10 µF electrolytic; 5× 22 pF; 5× 104 (100 nF) ceramic
- ~120 resistors (10 Ω, 100 Ω, 220 Ω, 330 Ω, 1 kΩ, 2 kΩ, 5.1 kΩ, 10 kΩ, 100 kΩ, 1 MΩ — **exact counts unconfirmed**)

## Storage

- Organizer case; small parts box; tutorial CD

## Useful for the bobber

| Part | Why it might matter |
|---|---|
| **GY-521 (MPU-6050)** | Tilt / motion on the bobber |
| **DHT11 / thermistor** | Ambient temperature |
| **DS1307 RTC** | Timestamped logs |
| **Buzzer / LEDs** | Fish alerts |
| **LCD1602** | Standalone depth readout (parallel interface) |
| **Water-level sensor** | Leak detection inside housing |
| **HC-SR04** | Air-only practice — **not** a substitute for the 200 kHz transducer |
| **Breadboards, jumpers, power module** | Prototyping beside the shield |

Motors, RFID, keypad, joystick, IR, relay, and the bonus Mega are general learning stock, not on the v1 sonar critical path.