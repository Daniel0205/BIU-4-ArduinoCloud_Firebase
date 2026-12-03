#include "thingProperties.h"
#include "DHT.h"
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <time.h>

#define DHTPIN 15
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

unsigned long ultimoEnvio = 0;
const unsigned long intervalo = 5000;

String obtenerFechaHora() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    return "SIN_HORA";
  }
  char buffer[25];
  strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeinfo);
  return String(buffer);
}

void initFirebase() {
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  Serial.println("NTP y Firebase Realtime Database configurados.");
}

void enviarFirebase(float t, float h) {
  if (WiFi.status() != WL_CONNECTED) return;

  String fechaHora = obtenerFechaHora();
  String payload = "{\"id_estacion\":\"" + String(STATION_ID) +
                   "\",\"temperatura\":" + String(t, 1) +
                   ",\"humedad\":" + String(h, 1) +
                   ",\"fecha_hora\":\"" + fechaHora + "\"}";

  String rutaBase = String(FIREBASE_URL) + "/estaciones/" + String(STATION_ID);
  String urlUltima = rutaBase + "/ultima_lectura.json";
  String urlHistorial = rutaBase + "/historial.json";

  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;

  // 1. Actualizar última lectura (PUT)
  http.begin(client, urlUltima);
  http.addHeader("Content-Type", "application/json");
  int codePut = http.PUT(payload);
  if (codePut > 0) {
    Serial.print("Firebase ultima_lectura HTTP: ");
    Serial.println(codePut);
  } else {
    Serial.print("Error PUT Firebase: ");
    Serial.println(http.errorToString(codePut));
  }
  http.end();

  // 2. Guardar en historial (POST)
  http.begin(client, urlHistorial);
  http.addHeader("Content-Type", "application/json");
  int codePost = http.POST(payload);
  if (codePost > 0) {
    Serial.print("Firebase historial HTTP: ");
    Serial.println(codePost);
  } else {
    Serial.print("Error POST Firebase: ");
    Serial.println(http.errorToString(codePost));
  }
  http.end();
}

void setup() {
  Serial.begin(115200);
  delay(1500);

  dht.begin();

  // Conectar WiFi y configurar propiedades de Arduino Cloud
  initProperties();

  // Inicializar sincronización NTP y envío a Firebase
  initFirebase();

  // Conectar Arduino Cloud
  Serial.println("Connecting Arduino Cloud...");

  setDebugMessageLevel(2);
  ArduinoCloud.begin(ArduinoIoTPreferredConnection);
  ArduinoCloud.printDebugInfo();
}

void loop() {
  ArduinoCloud.update();

  if (millis() - ultimoEnvio >= intervalo) {
    ultimoEnvio = millis();

    float t = dht.readTemperature();
    float h = dht.readHumidity();

    Temperatura = t;
    Humedad = h;

    enviarFirebase(t, h);

    Serial.print("Temperatura: ");
    Serial.print(Temperatura);
    Serial.print(" °C | Humedad: ");
    Serial.print(Humedad);
    Serial.println(" %");
  }
}