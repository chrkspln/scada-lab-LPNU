#ifndef LUM_SENSOR_H
#define LUM_SENSOR_H

#include <Arduino.h>

class LumSensor {
public:
    LumSensor(uint8_t pin = A0);

    void begin();

    int readRaw();

    float readPercent();

    float readLux();

private:
    uint8_t _pin;
};

#endif