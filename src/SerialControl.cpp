#include "SerialControl.h"
#include "MotorControl.h"
#include "ObstacleAvoidance.h"

static void printDistanceReport() {
    long dist = obstacleReadDistanceCm();
    Serial.print(F("Distance: "));
    if (dist < 0) {
        Serial.println(F("Out of range"));
    } else {
        Serial.print(dist);
        Serial.println(F(" cm"));
    }
}

void serialControlInit() {
    Serial.begin(SERIAL_BAUD_RATE);
}

void serialPrintHelp() {
    Serial.println(F("========================================"));
    Serial.println(F("  Smart Rover - Command Reference"));
    Serial.println(F("========================================"));
    Serial.println(F("  Modes:"));
    Serial.println(F("    1 : Obstacle Avoidance (Auto)"));
    Serial.println(F("    2 : Bluetooth App Control"));
    Serial.println(F("    3 : Serial Terminal Control"));
    Serial.println(F("    4 : Voice Command Control (BT)"));
    Serial.println(F("  Motion (Bluetooth / Serial):"));
    Serial.println(F("    F : Forward   B : Backward"));
    Serial.println(F("    L : Left      R : Right"));
    Serial.println(F("    S : Stop"));
    Serial.println(F("  Other:"));
    Serial.println(F("    + / - : Increase / Decrease speed"));
    Serial.println(F("    D     : Read ultrasonic distance"));
    Serial.println(F("    H / ? : Show this help menu"));
    Serial.println(F("========================================"));
}

void serialHandleCommand(char cmd, RoverMode* mode) {
    if (cmd == '\r' || cmd == '\n' || cmd == ' ') {
        return;
    }

    switch (cmd) {
        case 'F':
        case 'f':
            motorForward();
            Serial.println(F("Serial: Forward"));
            break;

        case 'B':
        case 'b':
            motorBackward();
            Serial.println(F("Serial: Backward"));
            break;

        case 'L':
        case 'l':
            motorTurnLeft();
            Serial.println(F("Serial: Turn Left"));
            break;

        case 'R':
        case 'r':
            motorTurnRight();
            Serial.println(F("Serial: Turn Right"));
            break;

        case 'S':
        case 's':
            motorStop();
            Serial.println(F("Serial: Stop"));
            break;

        case '+':
            motorIncreaseSpeed();
            Serial.print(F("Serial: Speed = "));
            Serial.println(motorGetSpeed());
            break;

        case '-':
            motorDecreaseSpeed();
            Serial.print(F("Serial: Speed = "));
            Serial.println(motorGetSpeed());
            break;

        case 'D':
        case 'd':
            printDistanceReport();
            break;

        case '1':
            *mode = MODE_OBSTACLE_AVOIDANCE;
            break;

        case '2':
            *mode = MODE_BLUETOOTH;
            break;

        case '3':
            *mode = MODE_SERIAL;
            break;

        case '4':
            *mode = MODE_VOICE;
            break;

        case 'H':
        case 'h':
        case '?':
            serialPrintHelp();
            break;

        default:
            Serial.print(F("Serial: Unknown command '"));
            Serial.print(cmd);
            Serial.println(F("' (send H for help)"));
            break;
    }
}
