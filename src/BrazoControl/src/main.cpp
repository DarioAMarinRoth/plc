#include <Arduino.h>

#include "../lib/ServoSystem/ServoSystem.h"

static ServoSystem servoSystem;
static int TRIGGER_PIN = 2;
static int STATUS_PIN = 13;
static int REST_ANGLE = 60;
static int ACTIVE_ANGLE = 180;
static unsigned long FILETER_MS = 50;

static void waitForLevel(int level);

void setup() {
  pinMode(TRIGGER_PIN, INPUT_PULLUP);
  pinMode(STATUS_PIN, OUTPUT);
  servoSystem.quickSet(90);
  servoSystem.smoothSet(REST_ANGLE);
  delay(500);
  servoSystem.detach();
  digitalWrite(STATUS_PIN, HIGH);
}

void loop() {
  waitForLevel(LOW);

  digitalWrite(STATUS_PIN, LOW);
  servoSystem.smoothSet(ACTIVE_ANGLE);
  delay(500);
  digitalWrite(STATUS_PIN, HIGH);

  waitForLevel(HIGH);

  digitalWrite(STATUS_PIN, LOW);
  servoSystem.smoothSet(REST_ANGLE);
  delay(500);
  servoSystem.detach();
  digitalWrite(STATUS_PIN, HIGH);
}

static void waitForLevel(int level) {
  unsigned long startTime = millis();
  while (millis() - startTime < FILETER_MS) {
    if (digitalRead(TRIGGER_PIN) != level) {
      startTime = millis();
    }
  }
}