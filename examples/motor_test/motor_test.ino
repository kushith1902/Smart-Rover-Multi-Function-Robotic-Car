/*
 * Smart Rover - Standalone Motor Direction Test
 *
 * Cycles the L298N motor driver through:
 *   Forward -> Stop -> Backward -> Stop -> Left -> Stop -> Right -> Stop
 *
 * Place the rover on a raised stand before running so wheels spin freely.
 */

const uint8_t PIN_ENA = 5;
const uint8_t PIN_IN1 = 7;
const uint8_t PIN_IN2 = 8;
const uint8_t PIN_IN3 = 9;
const uint8_t PIN_IN4 = 10;
const uint8_t PIN_ENB = 6;

const uint8_t TEST_SPEED = 160;

void setMotors(uint8_t in1, uint8_t in2, uint8_t in3, uint8_t in4, uint8_t pwm) {
    digitalWrite(PIN_IN1, in1);
    digitalWrite(PIN_IN2, in2);
    digitalWrite(PIN_IN3, in3);
    digitalWrite(PIN_IN4, in4);
    analogWrite(PIN_ENA, pwm);
    analogWrite(PIN_ENB, pwm);
}

void stopMotors() {
    setMotors(LOW, LOW, LOW, LOW, 0);
}

void setup() {
    Serial.begin(9600);
    pinMode(PIN_ENA, OUTPUT);
    pinMode(PIN_IN1, OUTPUT);
    pinMode(PIN_IN2, OUTPUT);
    pinMode(PIN_IN3, OUTPUT);
    pinMode(PIN_IN4, OUTPUT);
    pinMode(PIN_ENB, OUTPUT);
    stopMotors();
    Serial.println(F("Motor test starting in 2 seconds..."));
    delay(2000);
}

void loop() {
    Serial.println(F("Forward"));
    setMotors(HIGH, LOW, HIGH, LOW, TEST_SPEED);
    delay(1500);
    stopMotors();
    delay(1000);

    Serial.println(F("Backward"));
    setMotors(LOW, HIGH, LOW, HIGH, TEST_SPEED);
    delay(1500);
    stopMotors();
    delay(1000);

    Serial.println(F("Turn Left"));
    setMotors(LOW, HIGH, HIGH, LOW, TEST_SPEED);
    delay(1200);
    stopMotors();
    delay(1000);

    Serial.println(F("Turn Right"));
    setMotors(HIGH, LOW, LOW, HIGH, TEST_SPEED);
    delay(1200);
    stopMotors();
    delay(2000);
}
