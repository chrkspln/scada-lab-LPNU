#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino.h>
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

class TrafficDisplay {
public:
    TrafficDisplay(uint8_t addr, uint8_t cols, uint8_t rows);

    void begin(uint8_t sda_pin, uint8_t scl_pin);
    
    void showMode(bool isDay);

    void showStatus(const char* statusText);

    void showTime(uint32_t time);
    
    void showLum(int lumPercent);

private:
    LiquidCrystal_I2C _lcd;
    uint8_t _cols;
    uint8_t _rows;
};

#endif