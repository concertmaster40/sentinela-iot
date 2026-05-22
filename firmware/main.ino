#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>
#include <ArduinoJson.h>
#include "credentials.h"

const char* serverName = "http://10.16.0.15:8000/api/coleta";

DHT dht(4, DHT11);
String macAddress;

void setup() {
  Serial.begin(115200);
  dht.begin();
  
  Serial.print("Connecting to WiFi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  // Prevent infinite loop if WiFi is completely down
  int attempts = 0;
  while(WiFi.status() != WL_CONNECTED && attempts < 20) { 
    delay(500); 
    Serial.print(".");
    attempts++;
  }
  
  if(WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi Connected!");
    macAddress = WiFi.macAddress();
  } else {
    Serial.println("\nWiFi Connection Failed! Will retry in loop.");
  }
}

void loop() {
  // 1. Check WiFi Connection State
  if(WiFi.status() != WL_CONNECTED) {
    Serial.println("Error: WiFi disconnected. Reconnecting...");
    WiFi.disconnect();
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    delay(5000); 
    return; // Skip the rest of the loop until connected
  }

  // 2. Read Sensor Data
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  // 3. Handle Sensor Read Failures
  if (isnan(t) || isnan(h)) {
    Serial.println("Error: Failed to read from DHT sensor!");
    delay(10000); // Retry sooner if sensor fails
    return;
  }

  Serial.printf("Temperature: %.2f°C, Humidity: %.2f%%\n", t, h);

  // 4. Send HTTP Data with Error Checking
  HTTPClient http;
  StaticJsonDocument<200> doc;
  doc["mac_address"] = macAddress;
  doc["temperatura"] = t;
  doc["umidade"] = h;
  
  String payload;
  serializeJson(doc, payload);

  if (http.begin(serverName)) {
    http.addHeader("Content-Type", "application/json");
    int httpResponseCode = http.POST(payload);
    
    // Check if the server accepted the data
    if (httpResponseCode > 0) {
      Serial.print("Data sent successfully. Response code: ");
      Serial.println(httpResponseCode);
    } else {
      Serial.print("Error sending POST request. Error code: ");
      Serial.println(http.errorToString(httpResponseCode).c_str());
    }
    http.end();
  } else {
    Serial.println("Error: Unable to connect to the server URL.");
  }

  delay(300000); // Wait 5 minutes
}

