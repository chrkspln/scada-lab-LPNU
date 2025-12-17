#include "lum.h"

LumSensor::LumSensor(uint8_t pin)
    : _pin(pin) {}

void LumSensor::begin() {
    pinMode(_pin, INPUT);
}

int LumSensor::readRaw() {
    return analogRead(_pin);
}

float LumSensor::readPercent() {
    int raw = readRaw();
    return (raw / 1023.0f) * 100.0f;
}

float LumSensor::readLux() {
    int raw = readRaw();
    float voltage = raw * (3.3 / 1023.0);
    float resistance = (3.3 - voltage) * 10000.0 / voltage;
    float lux = 500.0 / (resistance / 1000.0);
    if (lux < 0) lux = 0;
    return lux;
}
