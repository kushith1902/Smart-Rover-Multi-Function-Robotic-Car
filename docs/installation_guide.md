# Installation & Arduino IDE Setup Guide

## 1. Software Requirements

- **Arduino IDE** (1.8.x or 2.x recommended)
- **Arduino AVR Boards** package (pre-installed with Arduino IDE)
- **Built-in Libraries Only:** `Arduino.h` and `SoftwareSerial.h` (no third-party library installation required)
- **Optional Android App** (for Bluetooth and Voice modes): Any SPP Bluetooth controller/terminal app (e.g., *Serial Bluetooth Terminal*, *Bluetooth RC Controller*, or *BT Voice Control for Arduino*)

## 2. Opening the Firmware in Arduino IDE

Arduino IDE requires a sketch file (`.ino`) to live inside a folder with the **exact same name** as the `.ino` file (`SmartRover/SmartRover.ino`).

Because this repository stores all source files under `src/`, follow either option below:

### Option A: Copy `src/` into a Sketch Folder (Recommended)
1. Copy the contents of `src/` into a new folder named `SmartRover/` on your computer (outside or ignored by Git).
2. Open `SmartRover/SmartRover.ino` in Arduino IDE.
3. All accompanying tabs (`Config.h`, `MotorControl.h/.cpp`, `ObstacleAvoidance.h/.cpp`, `BluetoothControl.h/.cpp`, `SerialControl.h/.cpp`, `VoiceControl.h/.cpp`) will load automatically.

### Option B: Rename Locally (For Quick Bench Testing)
Temporarily rename `src/` to `SmartRover/` to open directly in Arduino IDE. (Do not commit the rename if you want to keep the repository layout consistent.)

## 3. Verifying Pin Configuration Before Upload

Open `src/Config.h` and confirm every pin number matches your physical wiring:
- `PIN_MOTOR_ENA` (`5`), `PIN_MOTOR_IN1` (`7`), `PIN_MOTOR_IN2` (`8`)
- `PIN_MOTOR_IN3` (`9`), `PIN_MOTOR_IN4` (`10`), `PIN_MOTOR_ENB` (`6`)
- `PIN_ULTRASONIC_TRIG` (`11`), `PIN_ULTRASONIC_ECHO` (`12`)
- `PIN_BT_RX` (`2`), `PIN_BT_TX` (`3`)
- Baud rates: `9600` bps for both Serial and Bluetooth

## 4. Uploading to Arduino Uno

1. Connect the Arduino Uno to your PC using a USB Type-B cable.
2. Disconnect external motor power while testing the first upload (or place the rover on a raised stand so wheels spin freely).
3. In Arduino IDE:
   - **Tools → Board → Arduino AVR Boards → Arduino Uno**
   - **Tools → Port →** select the COM port for your Arduino Uno
4. Click **Verify** (checkmark icon) to compile.
5. Click **Upload** (arrow icon) to flash the board.
6. Open **Tools → Serial Monitor** and set:
   - Baud rate: **`9600`**
   - Line ending: **Newline** or **No line ending** (the firmware safely ignores `\r` and `\n`)

## 5. Pairing the HC-05 / HC-06 Bluetooth Module

1. Power on the Arduino Uno (with the HC-05/HC-06 connected through the `1 kΩ / 2 kΩ` voltage divider on `RXD`).
2. On your Android phone, open **Settings → Bluetooth** and scan for `HC-05` or `HC-06`.
3. Pair using the default PIN (`1234` or `0000` on standard modules).
4. Open your Bluetooth terminal/controller or voice app and connect to the paired module.
5. Send `H` to confirm the rover responds with the command summary.
