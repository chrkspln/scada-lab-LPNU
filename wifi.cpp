#include "wifi.h"

const char* ssid = "workstation";
const char* password = "Vzrjckjy2208@";

// const char* ssid = "polinaa";
// const char* password = "chrkspln";

void conWifi() 
{
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) 
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected.");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}
