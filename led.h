#ifndef LED_H
#define LED_H 

#include <Arduino.h>

class TrafficLight {
public:
    TrafficLight(uint8_t redPin, uint8_t yellowPin, uint8_t greenPin);
    
    void begin();

    void setRed();
    void setYellow();
    void setGreen();      
    void setRedYellow();
    
    void allOff();

    void blinkYellow(uint32_t interval_ms);

    bool isRedOn() const;
    bool isYellowOn() const;
    bool isGreenOn() const;

private:
    uint8_t _rPin, _yPin, _gPin;
    
    uint32_t _lastBlinkTime;
    bool _yellowState;
};

#endif