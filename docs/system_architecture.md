# System Architecture

This document shows the overall system design, hardware architecture, firmware module structure, and flowcharts for all four operating modes of **Smart Rover: Multi-Function Robotic Car**.

## 1. Overall System Block Diagram

```mermaid
flowchart LR
    subgraph Input["Input / Control Sources"]
        APP["Mobile App (Bluetooth)"]
        VOICE["Mobile App (Voice-to-Text)"]
        PC["PC Serial Monitor (USB)"]
        US["HC-SR04 Ultrasonic Sensor"]
    end

    subgraph Comm["Communication Layer"]
        BT["HC-05 / HC-06 Module"]
        USB["USB-to-Serial (D0 / D1)"]
    end

    subgraph MCU["Controller"]
        UNO["Arduino Uno (ATmega328P)"]
    end

    subgraph Actuation["Actuation Subsystem"]
        DRV["L298N Dual H-Bridge Driver"]
        ML["Left DC Motor(s)"]
        MR["Right DC Motor(s)"]
    end

    PWR["External Battery Pack"] --> DRV
    APP <--> BT
    VOICE <--> BT
    BT <-->|"SoftwareSerial (D2 / D3)"| UNO
    PC <--> USB
    USB <-->|"HardwareSerial (9600 bps)"| UNO
    US <-->|"TRIG D11 / ECHO D12"| UNO
    UNO -->|"PWM + Dir (D5-D10)"| DRV
    DRV --> ML
    DRV --> MR
```

## 2. How a Command Travels to the Motors

1. **Mobile App / Voice App:** Sends either a single character (e.g., `F`) or a delimited voice string (e.g., `*forward#` or `forward\n`) over Bluetooth.
2. **HC-05 / HC-06 Module:** Receives the RF packet and outputs serial UART data at `9600` bps on its `TXD` pin.
3. **Arduino Uno (`D2` / `SoftwareSerial`):** Reads incoming bytes inside `BluetoothControl` (manual mode) or `VoiceControl` (voice mode). In Serial mode, commands arrive over USB (`D0`/`D1`).
4. **Mode Dispatcher (`SmartRover.ino`):** Validates whether the input is a mode-switch (`1`–`4`), stop command, speed adjustment, or movement instruction. Switching modes always stops the motors first.
5. **Motor Control Module (`MotorControl.cpp`):** Converts high-level commands (`motorForward()`, `motorBackward()`, `motorTurnLeft()`, `motorTurnRight()`, `motorStop()`) into direction pin levels (`IN1`–`IN4`) and PWM duty cycles (`ENA`, `ENB`).
6. **L298N Motor Driver & DC Motors:** Switches higher battery current through its dual H-bridge channels to drive the left and right motors.

## 3. Firmware Module Architecture

```mermaid
flowchart TD
    MAIN["SmartRover.ino (Main Loop & Mode Switcher)"]
    CFG["Config.h (Pins, Baud Rates, Thresholds, Modes)"]
    MOT["MotorControl.h / .cpp"]
    OBS["ObstacleAvoidance.h / .cpp"]
    BT["BluetoothControl.h / .cpp"]
    SER["SerialControl.h / .cpp"]
    VOC["VoiceControl.h / .cpp"]

    MAIN --> CFG
    MAIN --> MOT
    MAIN --> OBS
    MAIN --> BT
    MAIN --> SER
    MAIN --> VOC

    OBS --> MOT
    OBS --> CFG
    BT --> MOT
    BT --> OBS
    BT --> CFG
    SER --> MOT
    SER --> OBS
    SER --> CFG
    VOC --> BT
    VOC --> MOT
    VOC --> CFG
    MOT --> CFG
```

## 4. Operating Mode Flowcharts

### 4.1 Obstacle Avoidance Mode (`MODE_OBSTACLE_AVOIDANCE`)

```mermaid
flowchart TD
    S["Start Obstacle Avoidance"] --> CHK{"Check BT/Serial for Stop or Mode Switch?"}
    CHK -->|Yes| SW["Stop Motors & Switch Mode"]
    CHK -->|No| ST{"Current State"}

    ST -->|AVOID_FORWARD| INT{"60 ms elapsed?"}
    INT -->|No| S
    INT -->|Yes| PING["Trigger HC-SR04 & Measure Echo"]
    PING --> CMP{"Distance > 0 and <= 25 cm?"}
    CMP -->|No| FWD["Drive Forward"] --> S
    CMP -->|Yes| REV["Stop, then Reverse (350 ms)"] --> S

    ST -->|AVOID_REVERSING| REVD{"350 ms elapsed?"}
    REVD -->|No| S
    REVD -->|Yes| TRN["Pivot Right or Left (alternating, 450 ms)"] --> S

    ST -->|AVOID_TURNING| TRND{"450 ms elapsed?"}
    TRND -->|No| S
    TRND -->|Yes| CLR["Stop & Return to AVOID_FORWARD"] --> S
```

### 4.2 Bluetooth Mobile App Control (`MODE_BLUETOOTH`)

```mermaid
flowchart TD
    B0["Wait for Byte on SoftwareSerial (D2)"] --> B1{"Byte Available?"}
    B1 -->|No| B0
    B1 -->|Yes| B2["Read Character"]
    B2 --> B3{"Ignore CR / LF / Space?"}
    B3 -->|Yes| B0
    B3 -->|No| B4{"Command Type"}
    B4 -->|"F / B / L / R / S"| B5["Update Motors & Reply via BT"] --> B0
    B4 -->|"+ / -"| B6["Adjust PWM Speed & Reply"] --> B0
    B4 -->|"D"| B7["Read HC-SR04 & Send Distance"] --> B0
    B4 -->|"1 / 2 / 3 / 4"| B8["Stop Motors & Switch Mode"] --> B0
    B4 -->|"H / ?"| B9["Send Help Summary"] --> B0
    B4 -->|Other| B10["Reply Unknown Command"] --> B0
```

### 4.3 Serial Terminal Control (`MODE_SERIAL`)

```mermaid
flowchart TD
    S0["Wait for Byte on USB Serial (9600 bps)"] --> S1{"Byte Available?"}
    S1 -->|No| S0
    S1 -->|Yes| S2["Read Character"]
    S2 --> S3{"Ignore CR / LF / Space?"}
    S3 -->|Yes| S0
    S3 -->|No| S4{"Command Type"}
    S4 -->|"F / B / L / R / S"| S5["Update Motors & Print Status"] --> S0
    S4 -->|"+ / -"| S6["Adjust PWM Speed & Print Value"] --> S0
    S4 -->|"D"| S7["Read HC-SR04 & Print Distance"] --> S0
    S4 -->|"1 / 2 / 3 / 4"| S8["Stop Motors & Switch Mode"] --> S0
    S4 -->|"H / ?"| S9["Print Full Help Menu"] --> S0
    S4 -->|Other| S10["Print Unknown Command"] --> S0
```

### 4.4 Voice Command Control (`MODE_VOICE`)

```mermaid
flowchart TD
    V0["Read Bytes from Bluetooth Stream"] --> V1{"Char == '*' ?"}
    V1 -->|Yes| V2["Reset Fixed char Buffer"] --> V0
    V1 -->|No| V3{"Char == '#', CR, or LF?"}
    V3 -->|No| V4["Append to Buffer (max 47 chars)"] --> V0
    V3 -->|Yes| V5["Trim Whitespace & Convert to Lowercase"]
    V5 --> V6{"Match Known Phrase?"}
    V6 -->|"forward / go forward / ahead"| V7["Forward & BT Ack"] --> V2
    V6 -->|"backward / back / reverse"| V8["Backward & BT Ack"] --> V2
    V6 -->|"left / turn left"| V9["Turn Left & BT Ack"] --> V2
    V6 -->|"right / turn right"| V10["Turn Right & BT Ack"] --> V2
    V6 -->|"stop / halt / brake"| V11["Stop & BT Ack"] --> V2
    V6 -->|"faster / slower"| V12["Adjust Speed & BT Ack"] --> V2
    V6 -->|"auto / bluetooth / serial / voice"| V13["Stop Motors & Switch Mode"] --> V2
    V6 -->|Other| V14["Send Unknown Command"] --> V2
```
