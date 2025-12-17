#include "mqtt.h"

const char* mqtt_server = "test.mosquitto.org";
const uint32_t mqtt_port = 1883;

const char* topicFridge = "espWemos/trafic_light/data";

WiFiClient mqttClient;
PubSubClient client(mqttClient);

const uint32_t reconnectDelay = 6000;
uint32_t lastReconnectAttempt = 0;

void initMQTT(Client& wifiClient, const char* broker, uint16_t port) {
  client.setClient(wifiClient);
  client.setServer(broker, port);
}

void reconnectMQTT() {
  uint32_t now = millis();
  if (client.connected()) return;

  if (now - lastReconnectAttempt > reconnectDelay) {
    Serial.print("Connecting to MQTT... ");
    if (client.connect("ESP8266Client-Fridge")) {
      Serial.println("connected");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" retrying...");
    }
    lastReconnectAttempt = now;
  }
}

void mqttLoop(uint32_t currentTime) {
  if (!client.connected()) {
    reconnectMQTT();
  }
  client.loop();
}

void publishMqtt(float lumPercent, bool IRSensor, bool lightMode, uint8_t traffic_light) {
  StaticJsonDocument<256> doc;
  doc["lum_percent"] = lumPercent;
  doc["stop_traffic"] = IRSensor ? 1 : 0;
  doc["trafic_mode"] = lightMode ? 1 : 0;
  doc["traffic_light"] = traffic_light;

  char buffer[256];
  size_t n = serializeJson(doc, buffer);

  client.publish(topicFridge, buffer, n);

  Serial.print("MQTT Published: ");
  Serial.println(buffer);
}
