#include "screen.h"

TrafficDisplay::TrafficDisplay(uint8_t addr, uint8_t cols, uint8_t rows) 
    : _lcd(addr, cols, rows){
    _cols = cols;
    _rows = rows;
}

void TrafficDisplay::begin(uint8_t sda_pin, uint8_t scl_pin) {
    Wire.begin(sda_pin, scl_pin); 
    
    _lcd.init();
    _lcd.backlight();
    
    _lcd.setCursor(0, 0);
    _lcd.print("System Start...");
    delay(1000);
    _lcd.clear();
}

void TrafficDisplay::showMode(bool isDay) {
    _lcd.setCursor(0, 0);
    _lcd.print("Mode: ");
    if (isDay) {
        _lcd.print("Day  "); 
    } else {
        _lcd.print("Night");
    }
}

void TrafficDisplay::showStatus(const char* statusText) {
    _lcd.setCursor(0, 1);
    _lcd.print("Stat: ");
    _lcd.print(statusText);
    _lcd.print("   ");
}

void TrafficDisplay::showTime(uint32_t time) {
    _lcd.setCursor(15, 1);
    _lcd.print(time);
}

void TrafficDisplay::showLum(int lumPercent) {
    _lcd.setCursor(11, 0);
    _lcd.print(lumPercent);
    _lcd.print("% ");
}