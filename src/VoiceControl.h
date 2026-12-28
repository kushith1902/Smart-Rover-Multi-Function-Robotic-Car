#ifndef VOICE_CONTROL_H
#define VOICE_CONTROL_H

#include <Arduino.h>
#include "Config.h"

/*
 * VoiceControl
 * Parses voice command phrases received over Bluetooth.
 * Supports both "*command#" format (common on Android voice apps) and
 * newline-terminated plain text strings.
 *
 * Uses a fixed char buffer instead of Arduino String to avoid heap
 * fragmentation on the ATmega328P (2 KB SRAM).
 */

void voiceInit();
void voiceResetBuffer();
void voiceUpdate(RoverMode* mode);

#endif // VOICE_CONTROL_H
