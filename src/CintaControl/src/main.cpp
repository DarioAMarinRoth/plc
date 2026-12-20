#include <Arduino.h>

// PLC control input
const int controlPin = 3;

// ULN2003 connections
const int IN1 = 12;
const int IN2 = 11;
const int IN3 = 10;
const int IN4 = 9;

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
}

void loop()
{
  if (digitalRead(controlPin) == LOW)
  {

    currentStep = (currentStep + 1) % 4;

    digitalWrite(IN1, steps[currentStep][0]);
    digitalWrite(IN2, steps[currentStep][1]);
    digitalWrite(IN3, steps[currentStep][2]);
    digitalWrite(IN4, steps[currentStep][3]);

    delay(stepDelay);
  }
  else
  {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
  }
}
