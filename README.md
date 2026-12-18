# Arduino Wireless Robotic Car

This repository contains the two Arduino IDE sketches:

- `UNO_RobotCar_Receiver.ino` — installed on the Arduino Uno mounted on the car.
- `NANO_RobotCar_Transmitter.ino` — installed on the Arduino Nano connected to the laptop.

## Current assumed pin configuration

### Arduino Uno (car)
| Part | Arduino pin |
|---|---:|
| L298N IN1 | D2 |
| L298N IN2 | D3 |
| L298N IN3 | D4 |
| L298N IN4 | D7 |
| Servo signal | A0 |
| ESP-01 TX -> Arduino RX | D8 |
| Arduino TX -> ESP-01 RX | D9 (through level divider) |

**Important:** the earlier ESP-01 wiring used Uno D2/D3. These pins are now assigned to L298N motor inputs, so the Uno-side ESP-01 serial wires must be moved to D8/D9 for this sketch.

### Arduino Nano (laptop side)
| Part | Arduino pin |
|---|---:|
| ESP-01 TX -> Arduino RX | D2 |
| Arduino TX -> ESP-01 RX | D3 (through level divider) |

Both ESP-01 modules need a stable regulated 3.3V supply, common ground, and EN/CH_PD held HIGH at 3.3V. Do not connect ESP-01 RX directly to a 5V Arduino TX pin.

## Wireless settings
- Wi-Fi access point: `RobotCar`
- Password: `12345678`
- Car TCP server: `192.168.4.1`
- Port: `8080`
- ESP-01 firmware assumed: AT firmware at 9600 baud

## Commands
| Command | Action |
|---|---|
| F | Forward |
| B | Backward |
| L | Left |
| R | Right |
| S | Stop |
| 0–9 | Servo position steps from 0° to 180° |

## Upload and test
1. Upload `UNO_RobotCar_Receiver.ino` to the Uno.
2. Upload `NANO_RobotCar_Transmitter.ino` to the Nano.
3. Power the car and allow the Uno ESP-01 access point to start.
4. Connect the Nano-side ESP-01 to the `RobotCar` access point automatically.
5. Open Nano Serial Monitor at **115200 baud** and send one command at a time.

## Important verification notes
These sketches are based on the latest remembered project configuration, not a fresh physical wiring inspection. Verify the pin connections before powering the motors. The Uno sketch assumes the ESP-01 is moved to D8/D9 to avoid the motor pins D2/D3.

The Nano sketch assumes the ESP-01 AT firmware accepts `AT+CIPSTART` and `AT+CIPSEND` in single-connection mode. If the module has different firmware or a different AT command version, its connection commands may need adjustment.
