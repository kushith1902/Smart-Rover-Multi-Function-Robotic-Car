/*
 * Smart Rover: Multi-Function Robotic Car
 * Target Board : Arduino Uno (ATmega328P)
 *
 * Operating Modes:
 *   1 - Obstacle Avoidance (HC-SR04 Ultrasonic Sensor)
 *   2 - Bluetooth Mobile App Control (HC-05 / HC-06)  [Default on boot]
 *   3 - Serial Terminal Control (USB Serial Monitor)
 *   4 - Voice Command Control (Compatible BT Voice App)
 *
 * IMPORTANT:
 *   This firmware uses a standard Arduino Uno reference pin configuration
 *   defined in Config.h. Verify all pin connections before powering motors.
 */

#include "Config.h"
#include "MotorControl.h"
#include "ObstacleAvoidance.h"
#include "BluetoothControl.h"
#include "SerialControl.h"
#include "VoiceControl.h"

static RoverMode currentMode = MODE_BLUETOOTH;

static const char* getModeName(RoverMode mode) {
    switch (mode) {
        case MODE_OBSTACLE_AVOIDANCE: return "Obstacle Avoidance";
        case MODE_BLUETOOTH:          return "Bluetooth App Control";
        case MODE_SERIAL:             return "Serial Terminal Control";
        case MODE_VOICE:              return "Voice Command Control";
        default:                      return "Unknown";
    }
}

static void applyModeChange(RoverMode newMode) {
    if (newMode == currentMode) {
        return;
    }

    // Always halt motors when switching between operating modes
    motorStop();
    currentMode = newMode;

    if (currentMode == MODE_OBSTACLE_AVOIDANCE) {
        obstacleAvoidanceReset();
    } else if (currentMode == MODE_VOICE) {
        voiceResetBuffer();
    }

    const char* name = getModeName(currentMode);
    Serial.print(F("Mode changed to: "));
    Serial.println(name);
    bluetoothPrint("Mode: ");
    bluetoothPrintln(name);
}

static bool tryGlobalModeSwitch(char c, RoverMode* nextMode) {
    if (c == '1') { *nextMode = MODE_OBSTACLE_AVOIDANCE; return true; }
    if (c == '2') { *nextMode = MODE_BLUETOOTH;          return true; }
    if (c == '3') { *nextMode = MODE_SERIAL;             return true; }
    if (c == '4') { *nextMode = MODE_VOICE;              return true; }
    return false;
}

void setup() {
    motorInit();
    obstacleInit();
    serialControlInit();
    bluetoothInit();
    voiceInit();

    Serial.println(F("Smart Rover initialized."));
    serialPrintHelp();
    Serial.print(F("Active Mode: "));
    Serial.println(getModeName(currentMode));

    bluetoothPrintln("Smart Rover ready. Default mode: Bluetooth.");
}

void loop() {
    RoverMode nextMode = currentMode;

    // 1. Always allow USB Serial to switch modes or stop the rover immediately
    while (Serial.available() > 0) {
        char cmd = (char)Serial.read();

        if (currentMode == MODE_SERIAL) {
            serialHandleCommand(cmd, &nextMode);
        } else if (tryGlobalModeSwitch(cmd, &nextMode)) {
            // Mode switch handled below
        } else if (cmd == 'S' || cmd == 's') {
            motorStop();
            Serial.println(F("Emergency Stop (Serial)."));
        } else if (cmd == 'H' || cmd == 'h' || cmd == '?') {
            serialPrintHelp();
        }

        if (nextMode != currentMode) {
            applyModeChange(nextMode);
            return;
        }
    }

    // 2. Run the currently active operating mode
    switch (currentMode) {
        case MODE_OBSTACLE_AVOIDANCE:
            obstacleAvoidanceUpdate();
            // Allow Bluetooth mode-switch or stop while in autonomous mode
            while (bluetoothAvailable()) {
                char btCmd = bluetoothReadChar();
                if (tryGlobalModeSwitch(btCmd, &nextMode)) {
                    applyModeChange(nextMode);
                    return;
                } else if (btCmd == 'S' || btCmd == 's') {
                    // Stop switches back to manual Bluetooth mode safely
                    applyModeChange(MODE_BLUETOOTH);
                    bluetoothPrintln("BT: Stopped -> Manual mode");
                    return;
                }
            }
            break;

        case MODE_BLUETOOTH:
            while (bluetoothAvailable()) {
                char btCmd = bluetoothReadChar();
                bluetoothHandleCommand(btCmd, &nextMode);
                if (nextMode != currentMode) {
                    applyModeChange(nextMode);
                    return;
                }
            }
            break;

        case MODE_SERIAL:
            // USB Serial commands are already processed above
            break;

        case MODE_VOICE:
            voiceUpdate(&nextMode);
            if (nextMode != currentMode) {
                applyModeChange(nextMode);
                return;
            }
            break;
    }
}
