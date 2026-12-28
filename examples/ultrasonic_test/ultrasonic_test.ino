/*
 * Smart Rover - Standalone HC-SR04 Ultrasonic Sensor Test
 *
 * Prints measured distance in centimetres to the Serial Monitor (9600 bps).
 */

const uint8_t PIN_TRIG = 11;
const uint8_t PIN_ECHO = 12;
const unsigned long TIMEOUT_US = 30000UL;

long readDistanceCm() {
    digitalWrite(PIN_TRIG, LOW);
    delayMicroseconds(2);
    digitalWrite(PIN_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(PIN_TRIG, LOW);

    unsigned long duration = pulseIn(PIN_ECHO, HIGH, TIMEOUT_US);
    if (duration == 0) {
        return -1;
    }
    return (long)(duration * 0.0343 / 2.0);
}

void setup() {
    Serial.begin(9600);
    pinMode(PIN_TRIG, OUTPUT);
    pinMode(PIN_ECHO, INPUT);
    digitalWrite(PIN_TRIG, LOW);
    Serial.println(F("HC-SR04 ultrasonic test started."));
}

void loop() {
    long dist = readDistanceCm();
    if (dist < 0) {
        Serial.println(F("Distance: Out of range"));
    } else {
        Serial.print(F("Distance: "));
        Serial.print(dist);
        Serial.println(F(" cm"));
    }
    delay(250);
}
