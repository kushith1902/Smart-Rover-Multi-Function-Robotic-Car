#include "ObstacleAvoidance.h"
#include "MotorControl.h"
#include "Config.h"

enum AvoidState {
    AVOID_FORWARD = 0,
    AVOID_REVERSING,
    AVOID_TURNING
};

static AvoidState avoidState = AVOID_FORWARD;
static unsigned long lastCheckMs = 0;
static unsigned long stateStartMs = 0;
static bool turnRightNext = true;

void obstacleInit() {
    pinMode(PIN_ULTRASONIC_TRIG, OUTPUT);
    pinMode(PIN_ULTRASONIC_ECHO, INPUT);
    digitalWrite(PIN_ULTRASONIC_TRIG, LOW);
    obstacleAvoidanceReset();
}

long obstacleReadDistanceCm() {
    // Ensure a clean 2 us LOW pulse before triggering
    digitalWrite(PIN_ULTRASONIC_TRIG, LOW);
    delayMicroseconds(2);

    // Send 10 us HIGH trigger pulse
    digitalWrite(PIN_ULTRASONIC_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(PIN_ULTRASONIC_TRIG, LOW);

    // Measure echo pulse width in microseconds (timeout prevents hanging)
    unsigned long duration = pulseIn(PIN_ULTRASONIC_ECHO, HIGH, ULTRASONIC_TIMEOUT_US);
    if (duration == 0) {
        return -1; // No echo received within timeout window
    }

    // Distance (cm) = (duration * speed of sound 0.0343 cm/us) / 2
    return (long)(duration * 0.0343 / 2.0);
}

void obstacleAvoidanceReset() {
    avoidState = AVOID_FORWARD;
    lastCheckMs = 0;
    stateStartMs = millis();
}

void obstacleAvoidanceUpdate() {
    unsigned long now = millis();

    switch (avoidState) {
        case AVOID_FORWARD: {
            if (now - lastCheckMs < OBSTACLE_CHECK_MS) {
                return;
            }
            lastCheckMs = now;

            long distanceCm = obstacleReadDistanceCm();
            if (distanceCm > 0 && distanceCm <= OBSTACLE_THRESHOLD_CM) {
                motorStop();
                motorBackward();
                avoidState = AVOID_REVERSING;
                stateStartMs = now;
            } else {
                motorForward();
            }
            break;
        }

        case AVOID_REVERSING: {
            if (now - stateStartMs >= AVOID_REVERSE_MS) {
                if (turnRightNext) {
                    motorTurnRight();
                } else {
                    motorTurnLeft();
                }
                turnRightNext = !turnRightNext; // Alternate turn direction
                avoidState = AVOID_TURNING;
                stateStartMs = now;
            }
            break;
        }

        case AVOID_TURNING: {
            if (now - stateStartMs >= AVOID_TURN_MS) {
                motorStop();
                avoidState = AVOID_FORWARD;
                lastCheckMs = 0;
            }
            break;
        }
    }
}
