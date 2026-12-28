#include "BluetoothControl.h"
#include "MotorControl.h"
#include "ObstacleAvoidance.h"
#include <SoftwareSerial.h>

// SoftwareSerial instance shared by BluetoothControl and VoiceControl
static SoftwareSerial btSerial(PIN_BT_RX, PIN_BT_TX);

static void sendDistanceReport() {
    long dist = obstacleReadDistanceCm();
    btSerial.print(F("Distance: "));
    if (dist < 0) {
        btSerial.println(F("Out of range"));
    } else {
        btSerial.print(dist);
        btSerial.println(F(" cm"));
    }
}

void bluetoothInit() {
    btSerial.begin(BT_BAUD_RATE);
}

bool bluetoothAvailable() {
    return btSerial.available() > 0;
}

char bluetoothReadChar() {
    return (char)btSerial.read();
}

void bluetoothPrint(const char* msg) {
    btSerial.print(msg);
}

void bluetoothPrintln(const char* msg) {
    btSerial.println(msg);
}

void bluetoothHandleCommand(char cmd, RoverMode* mode) {
    // Ignore line endings sent by some Bluetooth terminal apps
    if (cmd == '\r' || cmd == '\n' || cmd == ' ') {
        return;
    }

    switch (cmd) {
        case 'F':
        case 'f':
            motorForward();
            btSerial.println(F("BT: Forward"));
            break;

        case 'B':
        case 'b':
            motorBackward();
            btSerial.println(F("BT: Backward"));
            break;

        case 'L':
        case 'l':
            motorTurnLeft();
            btSerial.println(F("BT: Turn Left"));
            break;

        case 'R':
        case 'r':
            motorTurnRight();
            btSerial.println(F("BT: Turn Right"));
            break;

        case 'S':
        case 's':
            motorStop();
            btSerial.println(F("BT: Stop"));
            break;

        case '+':
            motorIncreaseSpeed();
            btSerial.print(F("BT: Speed = "));
            btSerial.println(motorGetSpeed());
            break;

        case '-':
            motorDecreaseSpeed();
            btSerial.print(F("BT: Speed = "));
            btSerial.println(motorGetSpeed());
            break;

        case 'D':
        case 'd':
            sendDistanceReport();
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
            btSerial.println(F("Commands: F/B/L/R/S, +/-, D=Dist, 1-4=Mode"));
            break;

        default:
            btSerial.print(F("BT: Unknown cmd '"));
            btSerial.print(cmd);
            btSerial.println(F("'"));
            break;
    }
}
