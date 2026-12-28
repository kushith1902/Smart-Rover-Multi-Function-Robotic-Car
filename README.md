# Smart Rover: Multi-Function Robotic Car

An Arduino Uno-based multi-function robotic car featuring ultrasonic obstacle avoidance, Bluetooth remote control, serial terminal operation, and voice command control.

![Platform](https://img.shields.io/badge/Platform-Arduino%20Uno-00979D)
![Language](https://img.shields.io/badge/Language-Embedded%20C%20%2F%20C%2B%2B-00599C)
![License](https://img.shields.io/badge/License-MIT-green)

> **Reference Configuration Notice:** Because the original `.ino` sketch was not present in the workspace when this repository was structured, this firmware uses a clean, standard Arduino Uno reference pinout and command set (centralized in [`src/Config.h`](src/Config.h)). Verify pins against your physical wiring before powering the motors, and see [`docs/testing_procedure.md`](docs/testing_procedure.md) for recording actual hardware test results.

---

## Table of Contents

1. [Project Overview](#1-project-overview)
2. [Project Objectives](#2-project-objectives)
3. [Features](#3-features)
4. [Hardware Components](#4-hardware-components)
5. [Software Requirements](#5-software-requirements)
6. [Technologies Used](#6-technologies-used)
7. [System Architecture & Block Diagram](#7-system-architecture--block-diagram)
8. [Operating Modes](#8-operating-modes)
9. [Hardware Pin Connections](#9-hardware-pin-connections)
10. [Firmware Architecture](#10-firmware-architecture)
11. [Installation & Arduino IDE Setup](#11-installation--arduino-ide-setup)
12. [How to Operate](#12-how-to-operate)
13. [Testing Procedure](#13-testing-procedure)
14. [Project Photographs](#14-project-photographs)
15. [Challenges Faced](#15-challenges-faced)
16. [Learning Outcomes](#16-learning-outcomes)
17. [Future Improvements](#17-future-improvements)
18. [Repository Structure](#18-repository-structure)
19. [Author Information](#19-author-information)
20. [License](#20-license)

---

## 1. Project Overview

**Smart Rover** is an undergraduate Electronics and Communication Engineering (ECE) embedded systems project built around the **Arduino Uno (ATmega328P)**. It integrates ultrasonic ranging, dual H-bridge DC motor driving, USB serial debugging, and wireless Bluetooth communication into a single modular codebase supporting **four operating modes**.

## 2. Project Objectives

- Interface DC geared motors with an Arduino Uno through an L298N dual H-bridge driver with PWM speed control.
- Measure forward obstacle distance using an HC-SR04 ultrasonic sensor with timeout protection.
- Implement reliable wireless UART control via an HC-05 / HC-06 Bluetooth module without losing the USB Serial Monitor.
- Structure the firmware into clean, reusable Embedded C/C++ modules suitable for the ATmega328P.
- Provide four distinct control modes with safe transitions that halt the motors on mode change.

## 3. Features

- **Four Operating Modes:** Obstacle Avoidance, Bluetooth Mobile App Control, Serial Terminal Control, and Voice Command Control.
- **Modular Firmware:** Dedicated `.h`/`.cpp` modules with a single [`src/Config.h`](src/Config.h) configuration file.
- **Non-Blocking Obstacle Avoidance:** Uses `millis()` timing so stop and mode-switch commands stay responsive during autonomous driving.
- **Adjustable PWM Speed:** Runtime speed increase (`+`) and decrease (`-`) between `100` and `255`.
- **Safe SRAM Usage:** Fixed-size C `char` buffer in the voice command parser avoids Arduino `String` heap fragmentation.
- **Standalone Hardware Tests:** Separate example sketches for motors, ultrasonic sensor, and Bluetooth bridge.

## 4. Hardware Components

| Component | Qty | Purpose |
|---|---|---|
| Arduino Uno (ATmega328P) | 1 | Main microcontroller |
| L298N Motor Driver | 1 | Dual H-bridge DC motor direction & PWM control |
| HC-SR04 Ultrasonic Sensor | 1 | Obstacle distance measurement |
| HC-05 / HC-06 Bluetooth Module | 1 | Wireless serial link with mobile apps |
| DC Geared Motors | 2 or 4 | Differential-drive locomotion |
| Robot Chassis Kit | 1 | Frame, wheels, mounting hardware |
| External Battery Pack | 1 | Dedicated motor power supply |
| 1 kΩ & 2 kΩ Resistors | 1 each | 5 V → 3.3 V voltage divider for Bluetooth `RXD` |
| Jumper Wires & USB Cable | Assorted | Connections, flashing, and Serial Monitor |

Detailed specifications and common-ground notes: [`hardware/components.md`](hardware/components.md).

## 5. Software Requirements

- **Arduino IDE** 1.8.x or 2.x
- **Built-in libraries only:** `Arduino.h` and `SoftwareSerial.h`
- **Mobile app (optional):** Any Bluetooth SPP terminal/controller app (Mode 2) or Bluetooth voice-to-text app (Mode 4)

## 6. Technologies Used

- Embedded C / Arduino C++
- Pulse-Width Modulation (PWM) for motor speed control
- Acoustic time-of-flight ranging (HC-SR04)
- UART Serial (`HardwareSerial` + `SoftwareSerial`)
- State-machine design using `millis()`
- Mermaid for architecture and flowchart documentation

## 7. System Architecture & Block Diagram

```mermaid
flowchart LR
    APP["Mobile App (BT / Voice)"] <--> BT["HC-05 / HC-06"]
    BT <-->|"SoftwareSerial (D2 / D3)"| UNO["Arduino Uno"]
    PC["PC Serial Monitor"] <-->|"USB (D0 / D1, 9600 bps)"| UNO
    US["HC-SR04 Sensor"] <-->|"TRIG D11 / ECHO D12"| UNO
    UNO -->|"PWM + Dir (D5-D10)"| L298N["L298N Motor Driver"]
    BAT["External Battery"] --> L298N
    L298N --> ML["Left DC Motor(s)"]
    L298N --> MR["Right DC Motor(s)"]
```

Full module diagrams and flowcharts for all four modes: [`docs/system_architecture.md`](docs/system_architecture.md).

## 8. Operating Modes

| Mode ID | Mode Name | Control Source | Key Behaviour |
|---|---|---|---|
| `1` | **Obstacle Avoidance** | HC-SR04 Ultrasonic Sensor | Drives forward; reverses (`350 ms`) and pivots (`450 ms`, alternating direction) when distance `<= 25 cm` |
| `2` | **Bluetooth App Control** *(default)* | HC-05 / HC-06 | Single-character commands (`F`, `B`, `L`, `R`, `S`, `+`, `-`, `D`, `H`) |
| `3` | **Serial Terminal Control** | USB Serial Monitor (`9600` bps) | Same single-character command set from a PC |
| `4` | **Voice Command Control** | BT Voice App | Parses `*phrase#` or newline-terminated text (`forward`, `backward`, `left`, `right`, `stop`, `faster`, `slower`, `auto`, etc.) |

Read how each mode works internally: [`docs/working_principle.md`](docs/working_principle.md).

## 9. Hardware Pin Connections

| Subsystem | Pin | Arduino Uno Pin |
|---|---|---|
| L298N Left | `ENA`, `IN1`, `IN2` | `D5` (PWM), `D7`, `D8` |
| L298N Right | `ENB`, `IN3`, `IN4` | `D6` (PWM), `D9`, `D10` |
| HC-SR04 | `TRIG`, `ECHO` | `D11`, `D12` |
| HC-05 / HC-06 | `TXD`, `RXD` | `D2` (direct), `D3` (via 1 kΩ/2 kΩ divider) |

Full wiring tables, truth table, and voltage divider schematic: [`hardware/pin_configuration.md`](hardware/pin_configuration.md).

## 10. Firmware Architecture

| File | Responsibility |
|---|---|
| [`src/SmartRover.ino`](src/SmartRover.ino) | `setup()`, `loop()`, mode switching, global Serial override |
| [`src/Config.h`](src/Config.h) | Pin numbers, baud rates, PWM limits, obstacle parameters, `RoverMode` enum |
| [`src/MotorControl.h`](src/MotorControl.h) / [`.cpp`](src/MotorControl.cpp) | L298N direction and PWM speed helpers |
| [`src/ObstacleAvoidance.h`](src/ObstacleAvoidance.h) / [`.cpp`](src/ObstacleAvoidance.cpp) | HC-SR04 ranging and non-blocking avoidance state machine |
| [`src/BluetoothControl.h`](src/BluetoothControl.h) / [`.cpp`](src/BluetoothControl.cpp) | Shared `SoftwareSerial` link and single-char BT command handler |
| [`src/SerialControl.h`](src/SerialControl.h) / [`.cpp`](src/SerialControl.cpp) | USB Serial Monitor menu and command handler |
| [`src/VoiceControl.h`](src/VoiceControl.h) / [`.cpp`](src/VoiceControl.cpp) | Fixed-buffer voice string parser over Bluetooth |

## 11. Installation & Arduino IDE Setup

1. Copy all files from [`src/`](src/) into a folder named `SmartRover/`.
2. Open `SmartRover/SmartRover.ino` in Arduino IDE.
3. Verify pin mappings in `Config.h`.
4. Select **Board: Arduino Uno** and your COM port, then **Verify** and **Upload**.

Complete walkthrough: [`docs/installation_guide.md`](docs/installation_guide.md).

## 12. How to Operate

Open Serial Monitor at **`9600` bps** (or connect a Bluetooth terminal app at **`9600` bps**):

| Command | Action |
|---|---|
| `1` / `2` / `3` / `4` | Switch to Obstacle Avoidance / Bluetooth / Serial / Voice mode |
| `F` / `B` / `L` / `R` / `S` | Forward / Backward / Turn Left / Turn Right / Stop |
| `+` / `-` | Increase / Decrease speed by `25` PWM |
| `D` | Read and print ultrasonic distance |
| `H` / `?` | Display help menu |

In **Voice Mode (`4`)**, speak/send phrases such as `forward`, `backward`, `left`, `right`, `stop`, `faster`, `slower`, `auto`, `manual`, or `serial` (plain newline-terminated or wrapped as `*phrase#`).

## 13. Testing Procedure

Standalone test sketches are available in [`examples/`](examples/):
- [`examples/motor_test/motor_test.ino`](examples/motor_test/motor_test.ino)
- [`examples/ultrasonic_test/ultrasonic_test.ino`](examples/ultrasonic_test/ultrasonic_test.ino)
- [`examples/bluetooth_test/bluetooth_test.ino`](examples/bluetooth_test/bluetooth_test.ino)

See [`docs/testing_procedure.md`](docs/testing_procedure.md) for step-by-step checks and pending hardware verification tables.

## 14. Project Photographs

Real photographs of the assembled rover have not been added yet. Place actual build photos inside [`media/`](media/) and circuit images inside [`hardware/`](hardware/). See [`media/README.md`](media/README.md).

## 15. Challenges Faced

- Avoiding UART conflict between USB Serial Monitor (`D0`/`D1`) and the HC-05/HC-06 Bluetooth module (solved by using `SoftwareSerial` on `D2`/`D3`).
- Protecting the 3.3 V Bluetooth `RXD` input from the 5 V Arduino Uno `TX` output (solved with a 1 kΩ / 2 kΩ voltage divider).
- Preventing `pulseIn()` from blocking indefinitely on missing echoes (solved with a `30 ms` timeout).
- Avoiding heap fragmentation on the Uno's 2 KB SRAM when parsing voice command text (solved with a fixed 48-byte `char` buffer).
- Ensuring safe transitions when changing operating modes (solved by calling `motorStop()` inside every mode switch).

## 16. Learning Outcomes

- Practical interfacing of sensors, wireless modules, and dual H-bridge motor drivers with Arduino Uno.
- Structuring embedded firmware into modular `.h` / `.cpp` files instead of a single monolithic sketch.
- Non-blocking control design using `millis()` state machines.
- Defensive embedded habits: safe boot state, voltage-level shifting, common ground, and input timeouts.

## 17. Future Improvements

- Add a servo motor under the HC-SR04 to scan left and right before choosing the turn direction.
- Add wheel encoders for straight-line PID correction and measured turn angles.
- Add battery voltage monitoring with low-voltage cutoff alert.
- Add real build photos, Fritzing schematic exports, and verified hardware test logs.

## 18. Repository Structure

```text
Smart-Rover-Robotic-Car/
├── README.md
├── LICENSE
├── .gitignore
├── src/
│   ├── SmartRover.ino
│   ├── Config.h
│   ├── MotorControl.h / .cpp
│   ├── ObstacleAvoidance.h / .cpp
│   ├── BluetoothControl.h / .cpp
│   ├── SerialControl.h / .cpp
│   └── VoiceControl.h / .cpp
├── hardware/
│   ├── components.md
│   └── pin_configuration.md
├── docs/
│   ├── system_architecture.md
│   ├── working_principle.md
│   ├── installation_guide.md
│   ├── testing_procedure.md
│   └── troubleshooting.md
├── examples/
│   ├── motor_test/motor_test.ino
│   ├── ultrasonic_test/ultrasonic_test.ino
│   └── bluetooth_test/bluetooth_test.ino
└── media/
    └── README.md
```

## 19. Author Information

- **Author:** Undergraduate ECE Student Project
- **Repository:** `Smart-Rover-Robotic-Car`
- **GitHub Topics:** `arduino`, `embedded-systems`, `embedded-c`, `robotics`, `robotic-car`, `bluetooth`, `hc-sr04`, `l298n`, `microcontroller`, `electronics`

## 20. License

This project is released under the [MIT License](LICENSE).
