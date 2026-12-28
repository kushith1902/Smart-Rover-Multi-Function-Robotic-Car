# Pin Configuration and Wiring

All pin numbers below match the constants defined in [`src/Config.h`](../src/Config.h).

> **Important:** Because this repository uses a standard Arduino Uno reference pinout, double-check every wire against your actual chassis before applying battery power. If your hardware uses different pins, update `src/Config.h` — all firmware modules will follow it automatically.

## 1. Master Pin Mapping Table

### L298N Motor Driver → Arduino Uno

| L298N Pin | Arduino Uno Pin | Signal Type | Function |
|---|---|---|---|
| `ENA` | `D5` | PWM Output | Left motor channel speed control (remove jumper on `ENA`) |
| `IN1` | `D7` | Digital Output | Left motor direction bit 1 |
| `IN2` | `D8` | Digital Output | Left motor direction bit 2 |
| `IN3` | `D9` | Digital Output | Right motor direction bit 1 |
| `IN4` | `D10` | Digital Output | Right motor direction bit 2 |
| `ENB` | `D6` | PWM Output | Right motor channel speed control (remove jumper on `ENB`) |
| `GND` | `GND` | Ground | Common reference ground with Arduino and battery |
| `+12V` (`VS`) | Battery `+` | Power Input | External motor supply (do **not** connect to Uno `5V` pin) |
| `+5V` | Uno `5V` *(optional)* | Power | Use L298N onboard 5 V jumper only per your driver board instructions |

### HC-SR04 Ultrasonic Sensor → Arduino Uno

| HC-SR04 Pin | Arduino Uno Pin | Signal Type | Function |
|---|---|---|---|
| `VCC` | `5V` | Power | 5 V regulated sensor supply |
| `GND` | `GND` | Ground | Common ground |
| `TRIG` | `D11` | Digital Output | 10 µs ultrasonic trigger pulse |
| `ECHO` | `D12` | Digital Input | Echo return pulse measured with `pulseIn()` |

### HC-05 / HC-06 Bluetooth Module → Arduino Uno

| Bluetooth Pin | Arduino Uno Pin | Signal Type | Notes |
|---|---|---|---|
| `VCC` | `5V` | Power | Check your module breakout board supports 5 V on `VCC` |
| `GND` | `GND` | Ground | Common ground |
| `TXD` | `D2` (`RX`) | Serial RX | Direct connection (3.3 V HIGH is valid for 5 V Uno input) |
| `RXD` | `D3` (`TX`) via divider | Serial TX | Use **1 kΩ / 2 kΩ voltage divider** to drop 5 V → ~3.3 V |

### Voltage Divider for Bluetooth `RXD`

```text
Arduino D3 (TX, 5V) ---[ 1 kΩ ]---+---> Bluetooth RXD (~3.3V)
                                  |
                              [ 2 kΩ ]
                                  |
                                 GND
```

### USB Serial Terminal

| Interface | Arduino Uno Pins | Baud Rate | Notes |
|---|---|---|---|
| USB-to-Serial | `D0` (RX), `D1` (TX) | `9600` bps | Kept free because Bluetooth uses `SoftwareSerial` on `D2`/`D3` |

## 2. Differential Drive Truth Table

| Motion | `IN1` | `IN2` | `IN3` | `IN4` | `ENA` (Left) | `ENB` (Right) |
|---|---|---|---|---|---|---|
| **Forward** | `HIGH` | `LOW` | `HIGH` | `LOW` | `currentSpeed` | `currentSpeed` |
| **Backward** | `LOW` | `HIGH` | `LOW` | `HIGH` | `currentSpeed` | `currentSpeed` |
| **Turn Left (Pivot)** | `LOW` | `HIGH` | `HIGH` | `LOW` | `turnSpeed` | `turnSpeed` |
| **Turn Right (Pivot)** | `HIGH` | `LOW` | `LOW` | `HIGH` | `turnSpeed` | `turnSpeed` |
| **Stop** | `LOW` | `LOW` | `LOW` | `LOW` | `0` | `0` |

> If either side spins backward when commanded **Forward**, swap the two motor wires connected to that side's L298N terminal (`OUT1`/`OUT2` or `OUT3`/`OUT4`).

## 3. Hardware Connection Diagram (Mermaid)

```mermaid
flowchart LR
    BAT["External Battery Pack"] -->|+VS| L298N["L298N Motor Driver"]
    BAT -.->|Common GND| GND["Shared Ground Bus"]

    USB["PC / USB Serial Monitor"] <-->|USB 9600 bps| UNO["Arduino Uno (ATmega328P)"]
    PHONE["Mobile App (BT / Voice)"] <-->|Bluetooth Link| BT["HC-05 / HC-06 Module"]

    BT -->|TXD -> D2| UNO
    UNO -->|D3 -> 1k/2k Divider -> RXD| BT

    US["HC-SR04 Ultrasonic Sensor"] -->|ECHO -> D12| UNO
    UNO -->|TRIG -> D11| US

    UNO -->|ENA=D5, IN1=D7, IN2=D8| L298N
    UNO -->|ENB=D6, IN3=D9, IN4=D10| L298N

    L298N -->|OUT1 / OUT2| ML["Left DC Motor(s)"]
    L298N -->|OUT3 / OUT4| MR["Right DC Motor(s)"]

    UNO -.->|GND| GND
    L298N -.->|GND| GND
    BT -.->|GND| GND
    US -.->|GND| GND
```

## 4. Circuit & Wiring Image Files

Once you export or photograph your physical circuit schematic and breadboard wiring, save them in this folder as:
- `hardware/circuit_diagram.png`
- `hardware/wiring_diagram.png`
