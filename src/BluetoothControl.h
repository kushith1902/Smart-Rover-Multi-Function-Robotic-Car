#ifndef BLUETOOTH_CONTROL_H
#define BLUETOOTH_CONTROL_H

#include <Arduino.h>
#include "Config.h"

/*
 * BluetoothControl
 * Handles HC-05 / HC-06 communication via SoftwareSerial and executes
 * single-character remote control commands.
 */

void bluetoothInit();
bool bluetoothAvailable();
char bluetoothReadChar();
void bluetoothPrint(const char* msg);
void bluetoothPrintln(const char* msg);

// Processes one command character. Updates *mode if a mode-switch command is received.
void bluetoothHandleCommand(char cmd, RoverMode* mode);

#endif // BLUETOOTH_CONTROL_H
