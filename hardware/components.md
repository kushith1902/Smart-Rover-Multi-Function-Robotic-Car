# Hardware Components

This document lists the hardware components used in **Smart Rover: Multi-Function Robotic Car** along with the role of each component in the system.

> **Note:** Exact motor ratings, battery chemistry, and chassis dimensions depend on the physical kit assembled. Update the optional remarks column if your build uses different specifications.

| # | Component | Quantity | Purpose in the Rover | Key Specifications / Notes |
|---|---|---|---|---|
| 1 | **Arduino Uno (ATmega328P)** | 1 | Main microcontroller; runs firmware, reads sensor data, decodes commands, and drives the L298N | 5 V logic, 16 MHz clock, 32 KB Flash, 2 KB SRAM, hardware UART + `SoftwareSerial` |
| 2 | **L298N Dual H-Bridge Motor Driver** | 1 | Controls direction and PWM speed of left and right DC motor channels | Dual channel, 2 A max per channel (check jumpers on `ENA`/`ENB`) |
| 3 | **HC-SR04 Ultrasonic Sensor** | 1 | Measures forward distance to obstacles for autonomous obstacle avoidance | 5 V supply, `TRIG`/`ECHO` interface, non-contact acoustic ranging |
| 4 | **HC-05 / HC-06 Bluetooth Module** | 1 | Wireless UART link between an Android mobile app and the Arduino Uno | Default baud rate `9600` bps; **3.3 V RX logic** (use voltage divider on TX from Uno) |
| 5 | **BO Geared DC Motors** | 2 or 4 | Drive left and right sides of the robot chassis | Wired in parallel per side for a 4WD chassis |
| 6 | **Robot Chassis Kit with Wheels** | 1 | Mechanical frame, wheels (and caster wheel for 2WD builds), mounting plates | Supports Arduino Uno, L298N, battery pack, and front-mounted HC-SR04 |
| 7 | **Battery Pack (External Motor Supply)** | 1 | Powers the L298N motor supply (`+12V` / `VS`) and optionally the Uno | Use a rechargeable pack appropriate for your DC motors (e.g., 7.4 V–12 V); **do not power DC motors from Arduino 5 V pin** |
| 8 | **Resistors (1 kΩ and 2 kΩ)** | 1 each | Voltage divider to step Arduino `D3` (5 V TX) down to ~3.3 V for Bluetooth `RX` | Protects the HC-05 / HC-06 `RX` pin from overvoltage |
| 9 | **Jumper Wires (M-M, M-F, F-F)** | Assorted | Electrical interconnections between Arduino, sensor, Bluetooth module, and L298N | Keep motor power wires heavier gauge than signal wires |
| 10 | **USB Type-B Cable** | 1 | Firmware upload and USB Serial Terminal control mode | Connects Arduino Uno to PC |

## Common Ground Requirement

Connect the **GND** of the external motor battery pack, the **L298N GND**, the **HC-05/HC-06 GND**, the **HC-SR04 GND**, and the **Arduino Uno GND** together. Without a common ground, PWM and direction signals will behave erratically.

## Adding Real Hardware Photos / Schematics

Place actual circuit diagrams (e.g., exported from Fritzing, KiCad, or neat hand-drawn scans) inside this `hardware/` folder as:

- `circuit_diagram.png`
- `wiring_diagram.png`

Real images are intentionally not auto-generated so that the repository reflects only genuine project documentation.
