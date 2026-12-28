# Troubleshooting Guide

Common hardware and software issues encountered when building and running **Smart Rover: Multi-Function Robotic Car**.

| Problem | Likely Cause | How to Fix |
|---|---|---|
| **Motors do not spin** | Battery dead/disconnected, `ENA`/`ENB` PWM jumpers missing or conflicting, or missing common ground | Confirm battery voltage at L298N `+12V`/`GND`. Connect `D5`→`ENA` and `D6`→`ENB` with the onboard jumpers **removed**. Tie battery `GND`, L298N `GND`, and Uno `GND` together. |
| **Rover turns instead of going straight** | One side's motor wires are reversed | Swap the two motor wires at `OUT1`/`OUT2` (left side) or `OUT3`/`OUT4` (right side). |
| **One side spins slower** | Slight motor friction/gearbox mismatch | Test with `examples/motor_test/motor_test.ino`; if needed, tune left/right PWM offset in `MotorControl.cpp`. |
| **Arduino resets when motors start** | Voltage sag from sharing power or weak batteries | Power DC motors from a dedicated external battery pack; never power BO motors from the Arduino `5V` pin. |
| **HC-SR04 always prints `Out of range`** | `TRIG`/`ECHO` swapped, loose jumper, or angled soft surface | Verify `TRIG`→`D11`, `ECHO`→`D12`, `VCC`→`5V`, `GND`→`GND`. Test against a flat hard wall using `examples/ultrasonic_test/ultrasonic_test.ino`. |
| **Bluetooth pairs but commands do nothing** | `TXD`/`RXD` swapped, wrong baud rate, or rover not in Mode 2/4 | Check `BT TXD`→`D2` and `D3`→voltage divider→`BT RXD`. Confirm module baud rate is `9600` bps and active mode is Bluetooth (`2`) or Voice (`4`). |
| **Garbage characters from Bluetooth** | Baud rate mismatch between HC-05/HC-06 and `Config.h` | Some HC-05 modules are configured to `38400` bps (AT mode) or another rate. Match `BT_BAUD_RATE` in `src/Config.h` or reconfigure via AT commands. |
| **Voice commands ignored** | App sends a phrase not listed in `VoiceControl.cpp` or no delimiter | Check the Serial Monitor (`Voice RX: "..."`) to see the exact string arriving. Confirm the app ends commands with `#` or newline (`\n`). |
| **Compile error: `Config.h: No such file or directory`** | Only `SmartRover.ino` was copied without the other `.h`/`.cpp` files | Copy **all** files inside `src/` together into a folder named `SmartRover/`. |
| **Arduino IDE asks to move `SmartRover.ino`** | Sketch file is inside `src/` instead of `SmartRover/` | Copy `src/` to a folder named `SmartRover/` and open `SmartRover/SmartRover.ino` (see [`docs/installation_guide.md`](installation_guide.md)). |
