#ifndef IR_MOTION_H
#define IR_MOTION_H

#include <Arduino.h>

class IRMotion {
public:
    IRMotion(uint8_t pin);

    void begin();

    bool detected();

    int readRaw();

    void printState();

private:
    uint8_t _pin;
    bool _state;
};

#endif
