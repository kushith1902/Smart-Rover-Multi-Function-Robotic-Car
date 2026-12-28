#include "MotorControl.h"
#include "Config.h"

static uint8_t currentSpeed = MOTOR_DEFAULT_SPEED;

static void applyWheelOutputs(uint8_t in1, uint8_t in2,
                              uint8_t in3, uint8_t in4,
                              uint8_t leftPwm, uint8_t rightPwm) {
    digitalWrite(PIN_MOTOR_IN1, in1);
    digitalWrite(PIN_MOTOR_IN2, in2);
    digitalWrite(PIN_MOTOR_IN3, in3);
    digitalWrite(PIN_MOTOR_IN4, in4);
    analogWrite(PIN_MOTOR_ENA, leftPwm);
    analogWrite(PIN_MOTOR_ENB, rightPwm);
}

void motorInit() {
    pinMode(PIN_MOTOR_ENA, OUTPUT);
    pinMode(PIN_MOTOR_IN1, OUTPUT);
    pinMode(PIN_MOTOR_IN2, OUTPUT);
    pinMode(PIN_MOTOR_IN3, OUTPUT);
    pinMode(PIN_MOTOR_IN4, OUTPUT);
    pinMode(PIN_MOTOR_ENB, OUTPUT);

    currentSpeed = MOTOR_DEFAULT_SPEED;
    motorStop();
}

void motorSetSpeed(uint8_t speed) {
    if (speed < MOTOR_MIN_SPEED) {
        currentSpeed = MOTOR_MIN_SPEED;
    } else if (speed > MOTOR_MAX_SPEED) {
        currentSpeed = MOTOR_MAX_SPEED;
    } else {
        currentSpeed = speed;
    }
}

uint8_t motorGetSpeed() {
    return currentSpeed;
}

void motorIncreaseSpeed() {
    if (currentSpeed + MOTOR_SPEED_STEP >= MOTOR_MAX_SPEED) {
        currentSpeed = MOTOR_MAX_SPEED;
    } else {
        currentSpeed += MOTOR_SPEED_STEP;
    }
}

void motorDecreaseSpeed() {
    if (currentSpeed <= MOTOR_MIN_SPEED + MOTOR_SPEED_STEP) {
        currentSpeed = MOTOR_MIN_SPEED;
    } else {
        currentSpeed -= MOTOR_SPEED_STEP;
    }
}

void motorForward() {
    applyWheelOutputs(HIGH, LOW, HIGH, LOW, currentSpeed, currentSpeed);
}

void motorBackward() {
    applyWheelOutputs(LOW, HIGH, LOW, HIGH, currentSpeed, currentSpeed);
}

void motorTurnLeft() {
    // Pivot left: left side backward, right side forward
    uint8_t turnSpeed = (currentSpeed < MOTOR_TURN_SPEED) ? currentSpeed : MOTOR_TURN_SPEED;
    applyWheelOutputs(LOW, HIGH, HIGH, LOW, turnSpeed, turnSpeed);
}

void motorTurnRight() {
    // Pivot right: left side forward, right side backward
    uint8_t turnSpeed = (currentSpeed < MOTOR_TURN_SPEED) ? currentSpeed : MOTOR_TURN_SPEED;
    applyWheelOutputs(HIGH, LOW, LOW, HIGH, turnSpeed, turnSpeed);
}

void motorStop() {
    applyWheelOutputs(LOW, LOW, LOW, LOW, 0, 0);
}
