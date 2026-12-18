# Wireless Robotic Car with Arduino

A four-wheel robotic car controlled wirelessly through two Arduino
boards and ESP8266 Wi-Fi modules. The vehicle uses an L298N motor driver
for movement and a servo-operated metal gripper for picking up and
releasing objects.

## Project Overview

The system is divided into two sections:

-   **Arduino Uno (Vehicle Controller):** Receives wireless commands and
    controls the DC motors and gripper servo.
-   **Arduino Nano (Remote Controller):** Connects to the vehicle over
    Wi-Fi and sends movement and servo commands from a computer.

## Hardware Components

-   Arduino Uno
-   Arduino Nano
-   2 × ESP8266 ESP-01 Wi-Fi modules
-   L298N dual H-bridge motor driver
-   DC geared motors and four-wheel chassis
-   Servo motor
-   Metal robotic gripper
-   DC-DC buck converter
-   Rechargeable Li-ion battery pack
-   Breadboard, jumper wires and connecting cables

## System Architecture

``` text
Computer
   |
USB Serial
   |
Arduino Nano
   |
ESP8266 Wi-Fi
   |
Wireless TCP Connection
   |
ESP8266 Wi-Fi
   |
Arduino Uno
   |                 |
L298N Motor Driver   Servo Motor
   |                 |
DC Motors            Metal Gripper
```

## Pin Connections

### Arduino Uno --- Vehicle Controller

  Component                Uno Pin
  ---------------------- ---------
  L298N IN1                     D2
  L298N IN2                     D3
  L298N IN3                     D4
  L298N IN4                     D7
  Gripper servo signal          A0
  ESP-01 TX → Uno RX            D8
  Uno TX → ESP-01 RX            D9

### Arduino Nano --- Remote Controller

  Component               Nano Pin
  --------------------- ----------
  ESP-01 TX → Nano RX           D2
  Nano TX → ESP-01 RX           D3

**ESP-01 voltage note:** ESP8266 modules require a stable 3.3 V supply.
Connect the grounds together and use suitable 3.3 V logic-level
conversion on the Arduino TX-to-ESP RX signal. Do not apply 5 V directly
to an ESP-01 input.

## Wireless Configuration

  Setting                   Value
  ------------------------- ---------------
  Wi-Fi network (SSID)      `RobotCar`
  Wi-Fi password            `12345678`
  Vehicle IP address        `192.168.4.1`
  TCP port                  `8080`
  ESP-01 serial baud rate   `9600`

The vehicle-side ESP-01 is configured as a Wi-Fi access point and TCP
server. The remote-side ESP-01 joins that network and opens a TCP
connection to the vehicle.

## Control Commands

  Command    Function
  ---------- ----------------------------------------------------------
  `F`        Move forward
  `B`        Move backward
  `L`        Turn left
  `R`        Turn right
  `S`        Stop
  `0`--`9`   Set gripper servo position from approximately 0° to 180°

## Software

The project uses the Arduino IDE. The repository contains two separate
sketches:

-   `UNO_RobotCar_Receiver.ino` --- upload to the Arduino Uno installed
    on the vehicle.
-   `NANO_RobotCar_Transmitter.ino` --- upload to the Arduino Nano
    connected to the computer.

### Upload and Operation

1.  Open the Uno sketch in Arduino IDE, select the Arduino Uno board and
    its connected port, then upload.
2.  Open the Nano sketch, select the Arduino Nano board and its
    connected port, then upload.
3.  Power the vehicle and allow its Wi-Fi access point to start.
4.  Open the Nano Serial Monitor at **115200 baud**.
5.  Send a command from the table above to control the vehicle.

Set the Serial Monitor line ending to **No line ending** or **Newline**.

## Repository Structure

``` text
Wireless-Robotic-Car/
│
├── UNO_RobotCar_Receiver.ino
├── NANO_RobotCar_Transmitter.ino
└── README.md
```

## Power and Wiring Notes

-   Use a regulated supply appropriate for the ESP-01 modules.
-   Ensure the Uno, Nano, motor driver and ESP modules share a common
    ground where required.
-   Keep motor power and logic power within the ratings of their
    respective components.
-   Check motor-driver enable jumpers and power connections before
    operation.
