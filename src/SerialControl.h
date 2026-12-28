#ifndef SERIAL_CONTROL_H
#define SERIAL_CONTROL_H

#include <Arduino.h>
#include "Config.h"

/*
 * SerialControl
 * Handles USB Serial Monitor / PC terminal command control.
 */

void serialControlInit();
void serialPrintHelp();
void serialHandleCommand(char cmd, RoverMode* mode);

#endif // SERIAL_CONTROL_H
