#include "mqtt.h"
#include "led.h"
#include "lum.h"
#include "ir_sensor.h"
#include "wifi.h"
#include "screen.h"

#define SCL D1
#define SDA D2
#define IR D3 
#define LUM A0
#define RED D7
#define GREEN D6
#define YELLOW D5

IRMotion IRS(IR);
LumSensor LumS(LUM);
TrafficLight Traffic(RED, YELLOW, GREEN);
TrafficDisplay Display(0x27, 16, 2);

const uint32_t mqttTimeout = 1000;
const uint32_t irGetTimeout = 500;
const uint32_t lumGetPause = 500;
const uint32_t yellowDuration = 2000;   // 2s
const uint32_t redDuration = 5000;      // 5s
const uint32_t yellowBlinkPause = 2000; // 2s

uint32_t lastTrackedTime = 0;
const uint32_t oneSec = 1000;

uint32_t lastGetIr = 0;
uint32_t lastGetLum = 0;
uint32_t lastPostMqtt = 0;
uint32_t lastYellow = 2;
uint32_t lastRed = 5;

uint8_t stopState = 0; 
uint32_t stopTimer = 0;

uint8_t lastStopState = 255;
bool lastMode = false;

float lumPercent;
bool IRState; 
bool trafficMode;
uint8_t trafficState;

void setup() {
  Serial.begin(115200);
  IRS.begin();
  LumS.begin();
  Traffic.begin();
  conWifi();
  Display.begin(SDA, SCL);
  initMQTT(mqttClient, mqtt_server, mqtt_port);
}

void loop() {
  uint32_t currentTime = millis();
  mqttLoop(currentTime);

  if (currentTime - lastPostMqtt > mqttTimeout){
    publishMqtt(lumPercent, IRState, trafficMode, trafficState);
    lastPostMqtt = currentTime;
  }

  if (trafficMode != lastMode) {
    Display.showMode(trafficMode);
    lastMode = trafficMode;
  }

  if (currentTime - lastGetLum > lumGetPause) {
    lumPercent = LumS.readPercent();
    Display.showLum(lumPercent);
    lastGetLum = currentTime;
  }

  if (lumPercent < 50) {
    trafficMode = 0; 
    trafficState = 1;
    Traffic.blinkYellow(yellowBlinkPause);
    Display.showStatus("Blinking");
    
    stopState = 0; 
  } 
  else {
    trafficMode = 1;

    switch (stopState) {
      
      case 0:
        Traffic.setGreen();
        Display.showStatus("Green ");
        trafficState = 0;
        
        if (currentTime - lastGetIr > irGetTimeout) {
          IRState = IRS.detected();
          
          if (IRState) {
            stopState = 1; 
            stopTimer = currentTime; 
          }
          lastGetIr = currentTime;
        }
        break;

      case 1:
        Traffic.setYellow();
        Display.showStatus("Yellow");
        trafficState = 1;
        if (currentTime - stopTimer >= yellowDuration) {
          stopState = 2;
          stopTimer = currentTime;
          lastYellow = 2;
        }

        if (currentTime - lastTrackedTime >= oneSec) {
          lastYellow--;
          Display.showTime(lastYellow);
          lastTrackedTime = currentTime;
        }
        break;

      case 2:
        Traffic.setRed();
        Display.showStatus("Red   ");
        trafficState = 2;
        if (currentTime - stopTimer >= redDuration) {
          stopState = 0;
          lastRed = 5;
        }

        if (currentTime - lastTrackedTime >= oneSec) {
          lastRed--;
          Display.showTime(lastRed);
          lastTrackedTime = currentTime;
        }
        break;
    }
  }

}
