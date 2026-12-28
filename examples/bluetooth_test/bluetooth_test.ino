/*
 * Smart Rover - Standalone HC-05 / HC-06 Bluetooth Echo Test
 *
 * Bridges data between USB Serial Monitor and Bluetooth SoftwareSerial (9600 bps).
 * Use a 1k/2k voltage divider between Arduino D3 (TX) and Bluetooth RXD.
 */

#include <SoftwareSerial.h>

const uint8_t PIN_BT_RX = 2; // Connects to Bluetooth TXD
const uint8_t PIN_BT_TX = 3; // Connects to Bluetooth RXD via voltage divider

SoftwareSerial btSerial(PIN_BT_RX, PIN_BT_TX);

void setup() {
    Serial.begin(9600);
    btSerial.begin(9600);
    Serial.println(F("Bluetooth bridge ready. Send text from phone or PC."));
}

void loop() {
    if (btSerial.available() > 0) {
        char c = (char)btSerial.read();
        Serial.write(c);
    }
    if (Serial.available() > 0) {
        char c = (char)Serial.read();
        btSerial.write(c);
    }
}
