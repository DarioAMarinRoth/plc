#include <Arduino.h>

// PLC control input
const int controlPin = 3;

// ULN2003 connections
const int IN1 = 12;
const int IN2 = 11;
const int IN3 = 10;
const int IN4 = 9;

const int IN1_2 = 8;
const int IN2_2 = 7;
const int IN3_2 = 6;
const int IN4_2 = 5;

// Adjust stepping speed
const int stepDelay = 5;

// Manual steps for high torque
const byte steps[4][4] = {
    {1, 1, 0, 0},
    {0, 1, 1, 0},
    {0, 0, 1, 1},
    {1, 0, 0, 1}};

int currentStep = 0;

void setup()
{
  pinMode(controlPin, INPUT_PULLUP);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(IN1_2, OUTPUT);
  pinMode(IN2_2, OUTPUT);
  pinMode(IN3_2, OUTPUT);
  pinMode(IN4_2, OUTPUT);
}

void loop()
{
  if (digitalRead(controlPin) == LOW)
  {

    currentStep = (currentStep + 1) % 4;

    digitalWrite(IN1, steps[currentStep][0]);
    digitalWrite(IN1_2, steps[currentStep][0]);
    digitalWrite(IN2, steps[currentStep][1]);
    digitalWrite(IN2_2, steps[currentStep][1]);
    digitalWrite(IN3, steps[currentStep][2]);
    digitalWrite(IN3_2, steps[currentStep][2]);
    digitalWrite(IN4, steps[currentStep][3]);
    digitalWrite(IN4_2, steps[currentStep][3]);

    delay(stepDelay);
  }
  else
  {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);

    digitalWrite(IN1_2, LOW);
    digitalWrite(IN2_2, LOW);
    digitalWrite(IN3_2, LOW);
    digitalWrite(IN4_2, LOW);
  }
}
