#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

/*
 * Smart Rover: Multi-Function Robotic Car
 * Central Pin Configuration and Operating Parameters
 *
 * NOTE: This is a standard Arduino Uno reference pin configuration.
 * Verify every pin against your physical chassis wiring before uploading.
 */

// -----------------------------------------------------------------------------
// L298N Motor Driver Pin Definitions
// -----------------------------------------------------------------------------
// Left motor channel (OUT1 / OUT2)
const uint8_t PIN_MOTOR_ENA = 5;   // PWM speed control for left motor(s)
const uint8_t PIN_MOTOR_IN1 = 7;   // Direction pin 1 for left motor(s)
const uint8_t PIN_MOTOR_IN2 = 8;   // Direction pin 2 for left motor(s)

// Right motor channel (OUT3 / OUT4)
const uint8_t PIN_MOTOR_IN3 = 9;   // Direction pin 1 for right motor(s)
const uint8_t PIN_MOTOR_IN4 = 10;  // Direction pin 2 for right motor(s)
const uint8_t PIN_MOTOR_ENB = 6;   // PWM speed control for right motor(s)

// -----------------------------------------------------------------------------
// HC-SR04 Ultrasonic Sensor Pin Definitions
// -----------------------------------------------------------------------------
const uint8_t PIN_ULTRASONIC_TRIG = 11;
const uint8_t PIN_ULTRASONIC_ECHO = 12;

// -----------------------------------------------------------------------------
// HC-05 / HC-06 Bluetooth Module Pin Definitions (SoftwareSerial)
// -----------------------------------------------------------------------------
// Arduino D2 (RX) <- Bluetooth TX
// Arduino D3 (TX) -> Voltage Divider (1k / 2k) -> Bluetooth RX
const uint8_t PIN_BT_RX = 2;
const uint8_t PIN_BT_TX = 3;

// -----------------------------------------------------------------------------
// Communication Baud Rates
// -----------------------------------------------------------------------------
const unsigned long SERIAL_BAUD_RATE = 9600UL;
const unsigned long BT_BAUD_RATE     = 9600UL;

// -----------------------------------------------------------------------------
// Motor Speed Settings (PWM range: 0 - 255)
// -----------------------------------------------------------------------------
const uint8_t MOTOR_DEFAULT_SPEED = 180;
const uint8_t MOTOR_TURN_SPEED    = 160;
const uint8_t MOTOR_MIN_SPEED     = 100;
const uint8_t MOTOR_MAX_SPEED     = 255;
const uint8_t MOTOR_SPEED_STEP    = 25;

// -----------------------------------------------------------------------------
// Obstacle Avoidance Parameters
// -----------------------------------------------------------------------------
const long OBSTACLE_THRESHOLD_CM         = 25;      // Minimum safe distance
const unsigned long ULTRASONIC_TIMEOUT_US = 30000UL; // ~5 m max echo wait
const unsigned long OBSTACLE_CHECK_MS    = 60UL;    // Sensor polling interval
const unsigned long AVOID_REVERSE_MS     = 350UL;   // Reverse duration
const unsigned long AVOID_TURN_MS        = 450UL;   // Pivot turn duration

// -----------------------------------------------------------------------------
// Operating Modes
// -----------------------------------------------------------------------------
enum RoverMode {
    MODE_OBSTACLE_AVOIDANCE = 1,
    MODE_BLUETOOTH          = 2,
    MODE_SERIAL             = 3,
    MODE_VOICE              = 4
};

#endif // CONFIG_H
