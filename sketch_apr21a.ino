#include <DHT.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <WiFiClientSecure.h>
#include "secrets.h"

#define DHTPIN 4
#define DHTTYPE DHT22

const int mqtt_port = 8883;

DHT dht(DHTPIN, DHTTYPE);
WiFiClientSecure espClient;
PubSubClient client(espClient);

void setup() {
  Serial.begin(115200);
  dht.begin();

  if (!ssid[0] || !password[0] || !mqtt_server[0] || !mqtt_user[0] || !mqtt_pass[0] || !mqtt_root_ca[0]) {
    Serial.println("Configure secrets.h credentials and the broker trusted root CA before connecting.");
    while (true) { delay(1000); }
  }

  espClient.setCACert(mqtt_root_ca);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");

  client.setServer(mqtt_server, mqtt_port);
  Serial.println("Connecting to HiveMQ...");
}

void reconnect() {
  while (!client.connected()) {
    if (client.connect("ESP32Client", mqtt_user, mqtt_pass)) {
      Serial.println("Connected to HiveMQ!");
    } else {
      Serial.print("Failed, rc=");
      Serial.print(client.state());
      Serial.println(" retrying in 5s...");
      delay(5000);
    }
  }
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  delay(2000);
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read sensor!");
    return;
  }

  String payload = "{\"temperature\":" + String(temperature) + 
                   ",\"humidity\":" + String(humidity) + "}";

  client.publish("sensor/dht22", payload.c_str());
  Serial.print("Published to cloud: ");
  Serial.println(payload);
}
