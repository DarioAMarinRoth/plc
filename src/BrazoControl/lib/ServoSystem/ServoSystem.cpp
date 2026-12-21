//
// Created by dario on 19/8/26.
//
#include "ServoSystem.h"

#include <Arduino.h>
#include <Servo.h>


ServoSystem::ServoSystem() {
    this->leftServoPin = 9;
    this->rightServoPin = 10;
    this->currentAngle = -1;
}


ServoSystem::ServoSystem(const uint8_t leftServoPin, const uint8_t rightServoPin) {
    this->leftServoPin = leftServoPin;
    this->rightServoPin = rightServoPin;
    this->currentAngle = -1;
}

void ServoSystem::quickSet(const int16_t angle) {
    constexpr uint16_t SETTLING_TIME_MS = 1000;
    const int16_t targetAngle = constrain(angle, MIN_ANGLE, MAX_ANGLE);

    this->leftServo.attach(this->leftServoPin, ServoSystem::MIN_LEFT_PW, ServoSystem::MAX_LEFT_PW);
    this->rightServo.attach(this->rightServoPin, ServoSystem::MIN_RIGHT_PW, ServoSystem::SAFE_MAX_ATTACH_PW);

    this->leftServo.writeMicroseconds(ServoSystem::getLeftPW(targetAngle));
    this->rightServo.writeMicroseconds(ServoSystem::getRightPW(targetAngle));

    delay(SETTLING_TIME_MS);
    this->leftServo.detach();
    this->rightServo.detach();
    this->currentAngle = targetAngle;
}


void ServoSystem::smoothSet(const int16_t angle) {
    const int16_t targetAngle = constrain(angle, MIN_ANGLE, MAX_ANGLE);

    if (targetAngle == this->currentAngle) {
        return;
    }

    this->leftServo.attach(this->leftServoPin, ServoSystem::MIN_LEFT_PW, ServoSystem::MAX_LEFT_PW);
    this->rightServo.attach(this->rightServoPin, ServoSystem::MIN_RIGHT_PW, ServoSystem::SAFE_MAX_ATTACH_PW);

    const int16_t step = (targetAngle > this->currentAngle) ? 1 : -1;
    constexpr uint16_t STEP_DELAY_MS = 12;

    for (int16_t i = this->currentAngle; i != targetAngle; i += step) {
        this->leftServo.writeMicroseconds(ServoSystem::getLeftPW(i));
        this->rightServo.writeMicroseconds(ServoSystem::getRightPW(i));
        delay(STEP_DELAY_MS);
    }

    // Asegura alcanzar el ángulo exacto (el bucle frena 1° antes)
    this->leftServo.writeMicroseconds(ServoSystem::getLeftPW(targetAngle));
    this->rightServo.writeMicroseconds(ServoSystem::getRightPW(targetAngle));

    // this->leftServo.detach();
    // this->rightServo.detach();
    this->currentAngle = targetAngle;
}

int16_t ServoSystem::getLeftPW(const int16_t desiredAngle) {
    return static_cast<int16_t>(map(desiredAngle, MIN_ANGLE, MAX_ANGLE, MIN_LEFT_PW, MAX_LEFT_PW));
}

int16_t ServoSystem::getRightPW(const int16_t desiredAngle) {
    return static_cast<int16_t>(map(invertAngle(desiredAngle), MIN_ANGLE, MAX_ANGLE, MIN_RIGHT_PW, MAX_RIGHT_PW));
}

int16_t ServoSystem::invertAngle(const int16_t angle) {
    return 180 - angle;
}
