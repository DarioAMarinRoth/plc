//
// Created by dario on 19/8/26.
//

#ifndef SERVO_TEST_SERVOSYSTEM_H
#define SERVO_TEST_SERVOSYSTEM_H

#include <Arduino.h>
#include <Servo.h>

#define MIN_ANGLE 0
#define MAX_ANGLE 180

class ServoSystem {
private:
    static constexpr int16_t MAX_RIGHT_PW = 1180;       // Empírico
    static constexpr int16_t MIN_RIGHT_PW = 350;        // Empírico
    static constexpr int16_t SAFE_MAX_ATTACH_PW = 2400;

    static constexpr int16_t MAX_LEFT_PW = 2300;        // Empírico
    static constexpr int16_t MIN_LEFT_PW = 660;         // Empírico

    Servo leftServo;
    Servo rightServo;
    uint8_t leftServoPin;
    uint8_t rightServoPin;
    int16_t currentAngle;

    static int16_t getLeftPW(int16_t desiredAngle);

    static int16_t getRightPW(int16_t desiredAngle);

    static int16_t invertAngle(int16_t angle);

public:
    ServoSystem();

    ServoSystem(uint8_t leftServoPin, uint8_t rightServoPin);

    void quickSet(int16_t angle);

    void smoothSet(int16_t angle);
};


#endif //SERVO_TEST_SERVOSYSTEM_H
