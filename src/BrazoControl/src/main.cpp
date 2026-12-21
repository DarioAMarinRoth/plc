#include <Arduino.h>
#include "../lib/ServoSystem/ServoSystem.h"

static ServoSystem servoSystem;
static int TRIGGER_PIN = 2;
static int STATUS_PIN = 13;

void setup() {
    pinMode(TRIGGER_PIN, INPUT_PULLUP);
    pinMode(STATUS_PIN, OUTPUT);
    servoSystem.smoothSet(0);
    delay(500);
    digitalWrite(STATUS_PIN, HIGH);
}

void loop() {
    while (digitalRead(TRIGGER_PIN) == HIGH) {
    }
    digitalWrite(STATUS_PIN, LOW);
    servoSystem.smoothSet(0);
    delay(500);
    digitalWrite(STATUS_PIN, HIGH);
    while (digitalRead(TRIGGER_PIN) == LOW) {
    }
    digitalWrite(STATUS_PIN, LOW);
    servoSystem.smoothSet(180);
    delay(500);
    digitalWrite(STATUS_PIN, HIGH);
}
