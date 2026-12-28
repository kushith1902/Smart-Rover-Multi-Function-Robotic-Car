# Testing Procedure

This checklist separates **Expected Behaviour** from **Actual Observed Behaviour** so that test results remain honest and verifiable.

> **Status:** No physical hardware test results are recorded yet. Complete the **Actual Observed Behaviour** and **Status** columns after flashing and testing on your assembled Arduino Uno rover.

## Safety Before Testing

- Verify polarity of the external battery pack before connecting to the L298N.
- Confirm the `1 kΩ / 2 kΩ` voltage divider is fitted between Arduino `D3` (TX) and Bluetooth `RXD`.
- Lift the rover on a stand for the first motor tests so the wheels can spin freely without running off the desk.

---

## 1. Motor Direction Test (`examples/motor_test/motor_test.ino`)

| Step | Action / Input | Expected Behaviour | Actual Observed Behaviour | Status |
|---|---|---|---|---|
| 1.1 | Forward phase | Both left and right wheels rotate forward | _Pending physical verification_ | Pending |
| 1.2 | Stop phase | All wheels come to a stop | _Pending physical verification_ | Pending |
| 1.3 | Backward phase | Both left and right wheels rotate backward | _Pending physical verification_ | Pending |
| 1.4 | Turn Left phase | Left wheel(s) reverse, right wheel(s) rotate forward | _Pending physical verification_ | Pending |
| 1.5 | Turn Right phase | Left wheel(s) rotate forward, right wheel(s) reverse | _Pending physical verification_ | Pending |

## 2. Ultrasonic Distance Measurement (`examples/ultrasonic_test/ultrasonic_test.ino`)

| Step | Action / Input | Expected Behaviour | Actual Observed Behaviour | Status |
|---|---|---|---|---|
| 2.1 | Open Serial Monitor at `9600` bps | Distance lines print every ~250 ms | _Pending physical verification_ | Pending |
| 2.2 | Place flat obstacle at ~10 cm | Readings stabilize near 10 cm | _Pending physical verification_ | Pending |
| 2.3 | Place flat obstacle at ~30 cm | Readings stabilize near 30 cm | _Pending physical verification_ | Pending |
| 2.4 | Aim sensor into open space (>4 m) | Prints `Distance: Out of range` (no hang) | _Pending physical verification_ | Pending |

## 3. Bluetooth Communication (`examples/bluetooth_test/bluetooth_test.ino`)

| Step | Action / Input | Expected Behaviour | Actual Observed Behaviour | Status |
|---|---|---|---|---|
| 3.1 | Pair phone with HC-05 / HC-06 | Module LED changes to connected blink pattern | _Pending physical verification_ | Pending |
| 3.2 | Send `hello` from phone terminal | `hello` appears in PC Serial Monitor | _Pending physical verification_ | Pending |
| 3.3 | Send `ok` from PC Serial Monitor | `ok` appears on phone terminal | _Pending physical verification_ | Pending |

## 4. Full Firmware — Serial Terminal Control (Mode `3`)

| Step | Command Sent | Expected Behaviour | Actual Observed Behaviour | Status |
|---|---|---|---|---|
| 4.1 | Boot rover | Motors stay stopped; boot banner prints; mode is Bluetooth | _Pending physical verification_ | Pending |
| 4.2 | `3` | Mode changes to `Serial Terminal Control` | _Pending physical verification_ | Pending |
| 4.3 | `F`, `B`, `L`, `R`, `S` | Rover performs matching motion and logs message | _Pending physical verification_ | Pending |
| 4.4 | `+` / `-` | PWM speed increments/decrements by `25` within `100`–`255` | _Pending physical verification_ | Pending |
| 4.5 | `D` | Current ultrasonic distance prints once | _Pending physical verification_ | Pending |
| 4.6 | `H` | Help menu prints | _Pending physical verification_ | Pending |

## 5. Full Firmware — Bluetooth App Control (Mode `2`)

| Step | Command Sent | Expected Behaviour | Actual Observed Behaviour | Status |
|---|---|---|---|---|
| 5.1 | `2` (or default boot) | Active mode is `Bluetooth App Control` | _Pending physical verification_ | Pending |
| 5.2 | `F`, `B`, `L`, `R`, `S` via app | Rover performs matching motion and sends `BT:` ack | _Pending physical verification_ | Pending |
| 5.3 | `+` / `-` via app | Speed updates and reports new PWM value | _Pending physical verification_ | Pending |
| 5.4 | `D` via app | Distance reading returned over Bluetooth | _Pending physical verification_ | Pending |

## 6. Full Firmware — Obstacle Avoidance (Mode `1`)

| Step | Condition | Expected Behaviour | Actual Observed Behaviour | Status |
|---|---|---|---|---|
| 6.1 | Send `1` | Motors stop briefly, mode switches to `Obstacle Avoidance` | _Pending physical verification_ | Pending |
| 6.2 | Clear path ahead (>25 cm) | Rover moves forward continuously | _Pending physical verification_ | Pending |
| 6.3 | Place obstacle within 25 cm | Rover stops, reverses (~350 ms), pivots (~450 ms), resumes forward | _Pending physical verification_ | Pending |
| 6.4 | Repeated obstacle trigger | Turn direction alternates right → left → right | _Pending physical verification_ | Pending |
| 6.5 | Send `S` over Bluetooth | Rover stops and exits back to manual Bluetooth mode | _Pending physical verification_ | Pending |

## 7. Full Firmware — Voice Command Control (Mode `4`)

| Step | Spoken / Sent Text | Expected Behaviour | Actual Observed Behaviour | Status |
|---|---|---|---|---|
| 7.1 | Send `4` | Active mode switches to `Voice Command Control` | _Pending physical verification_ | Pending |
| 7.2 | `*forward#` or `forward\n` | Rover moves forward; replies `Voice: Forward` | _Pending physical verification_ | Pending |
| 7.3 | `*backward#` or `back\n` | Rover moves backward; replies `Voice: Backward` | _Pending physical verification_ | Pending |
| 7.4 | `*turn left#` / `*turn right#` | Rover pivots left / right | _Pending physical verification_ | Pending |
| 7.5 | `*stop#` | Rover stops | _Pending physical verification_ | Pending |
| 7.6 | `*auto#` | Motors stop and mode switches to `Obstacle Avoidance` | _Pending physical verification_ | Pending |

## 8. Integration Test (Mode Switching Safety)

| Step | Scenario | Expected Behaviour | Actual Observed Behaviour | Status |
|---|---|---|---|---|
| 8.1 | While moving forward in Mode 2, send `3` | Motors stop immediately upon entering Mode 3 | _Pending physical verification_ | Pending |
| 8.2 | While running Mode 1, send `S` via USB Serial | Emergency stop triggers immediately | _Pending physical verification_ | Pending |
| 8.3 | Cycle `2 -> 3 -> 4 -> 1 -> 2` | Clean mode banner on each transition; no unexpected wheel jerk | _Pending physical verification_ | Pending |
