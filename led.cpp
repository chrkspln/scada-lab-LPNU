#include "led.h"

TrafficLight::TrafficLight(uint8_t redPin, uint8_t yellowPin, uint8_t greenPin) {
    _rPin = redPin;
    _yPin = yellowPin;
    _gPin = greenPin;
    
    _lastBlinkTime = 0;
    _yellowState = false;
}

void TrafficLight::begin() {
    pinMode(_rPin, OUTPUT);
    pinMode(_yPin, OUTPUT);
    pinMode(_gPin, OUTPUT);
    allOff();
}

void TrafficLight::setRed() {
    digitalWrite(_rPin, HIGH);
    digitalWrite(_yPin, LOW);
    digitalWrite(_gPin, LOW);
}

void TrafficLight::setYellow() {
    digitalWrite(_rPin, LOW);
    digitalWrite(_yPin, HIGH);
    digitalWrite(_gPin, LOW);
}

void TrafficLight::setGreen() {
    digitalWrite(_rPin, LOW);
    digitalWrite(_yPin, LOW);
    digitalWrite(_gPin, HIGH);
}

void TrafficLight::setRedYellow() {
    digitalWrite(_rPin, HIGH);
    digitalWrite(_yPin, HIGH);
    digitalWrite(_gPin, LOW);
}

void TrafficLight::allOff() {
    digitalWrite(_rPin, LOW);
    digitalWrite(_yPin, LOW);
    digitalWrite(_gPin, LOW);
}

void TrafficLight::blinkYellow(uint32_t interval_ms) {
    digitalWrite(_rPin, LOW);
    digitalWrite(_gPin, LOW);

    if (millis() - _lastBlinkTime >= interval_ms) {
        _lastBlinkTime = millis();
        _yellowState = !_yellowState;
        digitalWrite(_yPin, _yellowState ? HIGH : LOW);
    }
}

bool TrafficLight::isRedOn() const {
    return digitalRead(_rPin) == HIGH;
}

bool TrafficLight::isYellowOn() const {
    return digitalRead(_yPin) == HIGH;
}

bool TrafficLight::isGreenOn() const {
    return digitalRead(_gPin) == HIGH;
}