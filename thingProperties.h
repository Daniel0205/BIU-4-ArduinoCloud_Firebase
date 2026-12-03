#ifndef THING_PROPERTIES_H
#define THING_PROPERTIES_H

#include <WiFi.h>
#include <ArduinoIoTCloud.h>
#include <Arduino_ConnectionHandler.h>

const char DEVICE_LOGIN_NAME[] = "YOUR_DEVICE_ID";
const char DEVICE_KEY[] = "YOUR_DEVICE_KEY";

const char SSID[] = "Wokwi-GUEST";
const char PASS[] = "";

// Configuración de conexión a Firebase Realtime Database e identificador de estación
#define FIREBASE_URL "https://biu-estacion-meteorologica-default-rtdb.europe-west1.firebasedatabase.app"
#define STATION_ID "estacion_01"

// Configuración de conexión NTP (zona horaria en segundos, ej. 3600 para CET / UTC+1)
const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 3600;
const int daylightOffset_sec = 0;

float Temperatura;
float Humedad;

// Configuración de conexión Arduino Cloud
WiFiConnectionHandler ArduinoIoTPreferredConnection(SSID, PASS);

void initProperties() {

  Serial.println("Connecting WiFi...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID, PASS);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected!");

  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // Configurar Arduino Cloud
  Serial.println("Configuring Arduino Cloud...");

  ArduinoCloud.setBoardId(DEVICE_LOGIN_NAME);
  ArduinoCloud.setSecretDeviceKey(DEVICE_KEY);

  ArduinoCloud.addProperty(
    Temperatura, READ, ON_CHANGE, NULL
  );

  ArduinoCloud.addProperty(
    Humedad, READ, ON_CHANGE, NULL
  );

  Serial.println("Arduino Cloud configured!");
}

#endif