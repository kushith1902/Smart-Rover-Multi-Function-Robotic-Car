# Working Principle

This document explains how each subsystem and operating mode works in **Smart Rover: Multi-Function Robotic Car**.

## 1. Differential Drive Motor Control

The rover steers like a tracked vehicle (differential drive) using two independently controlled motor channels on the L298N H-bridge:

- **Forward / Backward:** Both sides spin in the same direction.
- **Pivot Left:** Left side reverses while right side moves forward.
- **Pivot Right:** Left side moves forward while right side reverses.
- **Stop:** All direction pins go `LOW` and PWM outputs go to `0`.

Speed is regulated using 8-bit PWM (`analogWrite()` from `0` to `255`) on `ENA` (`D5`) and `ENB` (`D6`). The speed is clamped between `MOTOR_MIN_SPEED` (`100`) and `MOTOR_MAX_SPEED` (`255`) so the BO geared motors have enough torque to overcome static friction.

## 2. Ultrasonic Distance Measurement (HC-SR04)

1. `TRIG` (`D11`) is pulled `LOW` for `2 µs` to settle, then pulsed `HIGH` for `10 µs`.
2. The HC-SR04 transmits an ultrasonic burst and holds `ECHO` (`D12`) `HIGH` for the round-trip travel time.
3. `pulseIn(PIN_ULTRASONIC_ECHO, HIGH, 30000UL)` measures the pulse duration in microseconds. The `30 ms` timeout prevents the Arduino from freezing when no echo returns.
4. Distance is computed from the speed of sound (`~343 m/s = 0.0343 cm/µs`):

$$d\text{ (cm)} = \frac{\text{duration (µs)} \times 0.0343}{2}$$

If `duration == 0`, the function returns `-1` to indicate an out-of-range reading.

## 3. Operating Modes Explained

### Mode 1: Obstacle Avoidance (`1`)
Uses a small non-blocking state machine driven by `millis()` so the Arduino remains responsive to stop/mode-switch commands over USB Serial or Bluetooth:
- **`AVOID_FORWARD`:** Polls the HC-SR04 every `60 ms`. Keeps driving forward while the path is clear (or out of range).
- **`AVOID_REVERSING`:** Triggered when a valid echo is `<= 25 cm`. Reverses for `350 ms`.
- **`AVOID_TURNING`:** Pivots for `450 ms`, alternating between right and left on each obstacle encounter to reduce repeated corner trapping, then resumes `AVOID_FORWARD`.

### Mode 2: Bluetooth Mobile App Control (`2` — Default on Boot)
Starts by default so the rover stays stationary until the user connects and sends a command. Single-character commands are received over `SoftwareSerial` (`D2`/`D3`, `9600` bps) from a compatible Bluetooth terminal or controller app.

### Mode 3: Serial Terminal Control (`3`)
Accepts the same single-character commands over the Arduino's USB Serial Monitor (`9600` bps). This is useful for bench testing, checking distance readings (`D`), and debugging motor directions before running on battery power.

### Mode 4: Voice Command Control (`4`)
Uses speech-to-text on a smartphone app (such as *Arduino Bluetooth Voice Control* apps) that transmits spoken words over Bluetooth. The firmware parses both `*phrase#` framed strings and newline-terminated plain text into a fixed 48-byte C `char` buffer (avoiding Arduino `String` heap fragmentation on the Uno's 2 KB SRAM).

## 4. Safety Behaviour

- **Boot State:** Initializes all motor outputs `LOW` / PWM `0` and enters `MODE_BLUETOOTH` (idle).
- **Mode Switching:** Calling `applyModeChange()` always calls `motorStop()` before activating the next mode.
- **Global Serial Override:** Sending `1`–`4` or `S` over USB Serial works from any operating mode so the rover can be halted immediately during tethered testing.
- **Autonomous Escape:** Sending `S` over Bluetooth while in Obstacle Avoidance mode stops the rover and switches back to manual Bluetooth mode.
