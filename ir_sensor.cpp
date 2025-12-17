#include "ir_sensor.h"

IRMotion::IRMotion(uint8_t pin)
    : _pin(pin), _state(false) {}

void IRMotion::begin() {
    pinMode(_pin, INPUT);
}

bool IRMotion::detected() {
    _state = (digitalRead(_pin) == HIGH);
    return _state;
}

int IRMotion::readRaw() {
    return digitalRead(_pin);
}

void IRMotion::printState() {
    if (detected()) {
        Serial.println("Motion detected!");
    } else {
        Serial.println("No motion");
    }
}
