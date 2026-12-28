#include "VoiceControl.h"
#include "BluetoothControl.h"
#include "MotorControl.h"
#include <ctype.h>
#include <string.h>

static const uint8_t VOICE_BUFFER_SIZE = 48;
static char voiceBuffer[VOICE_BUFFER_SIZE];
static uint8_t voiceIndex = 0;

static void normalizeCommand(char* text) {
    // Trim leading spaces
    uint8_t start = 0;
    while (text[start] == ' ' || text[start] == '\t') {
        start++;
    }
    if (start > 0) {
        uint8_t i = 0;
        while (text[start + i] != '\0') {
            text[i] = text[start + i];
            i++;
        }
        text[i] = '\0';
    }

    // Trim trailing spaces and convert to lowercase
    size_t len = strlen(text);
    while (len > 0 && (text[len - 1] == ' ' || text[len - 1] == '\t')) {
        text[len - 1] = '\0';
        len--;
    }
    for (size_t i = 0; i < len; i++) {
        text[i] = (char)tolower((unsigned char)text[i]);
    }
}

static bool matchesAny(const char* cmd, const char* opt1, const char* opt2 = NULL, const char* opt3 = NULL) {
    if (opt1 != NULL && strcmp(cmd, opt1) == 0) return true;
    if (opt2 != NULL && strcmp(cmd, opt2) == 0) return true;
    if (opt3 != NULL && strcmp(cmd, opt3) == 0) return true;
    return false;
}

static void executeVoiceCommand(char* cmd, RoverMode* mode) {
    normalizeCommand(cmd);
    if (cmd[0] == '\0') {
        return;
    }

    Serial.print(F("Voice RX: \""));
    Serial.print(cmd);
    Serial.println(F("\""));

    if (matchesAny(cmd, "forward", "go forward", "move forward") || strcmp(cmd, "ahead") == 0) {
        motorForward();
        bluetoothPrintln("Voice: Forward");
    } else if (matchesAny(cmd, "backward", "back", "reverse") || strcmp(cmd, "go back") == 0) {
        motorBackward();
        bluetoothPrintln("Voice: Backward");
    } else if (matchesAny(cmd, "left", "turn left", "go left")) {
        motorTurnLeft();
        bluetoothPrintln("Voice: Turn Left");
    } else if (matchesAny(cmd, "right", "turn right", "go right")) {
        motorTurnRight();
        bluetoothPrintln("Voice: Turn Right");
    } else if (matchesAny(cmd, "stop", "halt", "brake")) {
        motorStop();
        bluetoothPrintln("Voice: Stop");
    } else if (matchesAny(cmd, "faster", "speed up", NULL)) {
        motorIncreaseSpeed();
        bluetoothPrintln("Voice: Speed increased");
    } else if (matchesAny(cmd, "slower", "slow down", NULL)) {
        motorDecreaseSpeed();
        bluetoothPrintln("Voice: Speed decreased");
    } else if (matchesAny(cmd, "obstacle", "auto", "avoid")) {
        *mode = MODE_OBSTACLE_AVOIDANCE;
    } else if (matchesAny(cmd, "bluetooth", "manual", "2")) {
        *mode = MODE_BLUETOOTH;
    } else if (matchesAny(cmd, "serial", "3", NULL)) {
        *mode = MODE_SERIAL;
    } else if (matchesAny(cmd, "voice", "4", NULL)) {
        *mode = MODE_VOICE;
    } else if (strcmp(cmd, "1") == 0) {
        *mode = MODE_OBSTACLE_AVOIDANCE;
    } else {
        bluetoothPrintln("Voice: Unknown command");
    }
}

void voiceInit() {
    voiceResetBuffer();
}

void voiceResetBuffer() {
    voiceIndex = 0;
    voiceBuffer[0] = '\0';
}

void voiceUpdate(RoverMode* mode) {
    while (bluetoothAvailable()) {
        char c = bluetoothReadChar();

        // '*' marks start of a framed voice command on many Android apps
        if (c == '*') {
            voiceResetBuffer();
            continue;
        }

        // '#' or newline terminates the command
        if (c == '#' || c == '\n' || c == '\r') {
            if (voiceIndex > 0) {
                voiceBuffer[voiceIndex] = '\0';
                executeVoiceCommand(voiceBuffer, mode);
                voiceResetBuffer();
            }
            continue;
        }

        // Append character if buffer has space
        if (voiceIndex < VOICE_BUFFER_SIZE - 1) {
            voiceBuffer[voiceIndex++] = c;
        }
    }
}
