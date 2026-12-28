#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

#include <Arduino.h>

/*
 * MotorControl
 * Low-level differential drive control for an L298N H-bridge motor driver.
 */

void motorInit();
void motorSetSpeed(uint8_t speed);
uint8_t motorGetSpeed();
void motorIncreaseSpeed();
void motorDecreaseSpeed();

void motorForward();
void motorBackward();
void motorTurnLeft();
void motorTurnRight();
void motorStop();

#endif // MOTOR_CONTROL_H
