# BIU-4 Arduino Cloud + Firebase

Estación meteorológica simulada en Wokwi: un ESP32 lee temperatura y humedad de un sensor DHT22 (pin 15). Publica las lecturas en Arduino Cloud (`Temperatura`, `Humedad`) y en Firebase Realtime Database cada 5 segundos.

## Archivos

- `sketch.ino`: lógica principal (lectura del DHT22, envío a Firebase).
- `thingProperties.h`: credenciales, WiFi, NTP y propiedades de Arduino Cloud.
- `diagram.json`: circuito de Wokwi (ESP32 DevKit C v4 + DHT22).
- `libraries.txt`: librerías requeridas.

## Requisitos

- Cuenta en [Arduino Cloud](https://app.arduino.cc) con un dispositivo creado (Device ID y Secret Key).
- Proyecto de Firebase con Realtime Database (reglas que permitan escritura en `/estaciones`).
- Cuenta en [Wokwi](https://wokwi.com), o VS Code con la extensión de Wokwi.

## Configuración

En `thingProperties.h` reemplaza los placeholders:

| Constante | Valor |
|---|---|
| `DEVICE_LOGIN_NAME` | Device ID de Arduino Cloud |
| `DEVICE_KEY` | Secret Key del dispositivo |
| `FIREBASE_URL` | URL de la Realtime Database, p. ej. `https://<proyecto>-default-rtdb.<region>.firebasedatabase.app` |
| `STATION_ID` | Identificador de la estación, p. ej. `estacion_01` |

`SSID`/`PASS` ya están configurados como `Wokwi-GUEST` (red WiFi de la simulación). `gmtOffset_sec` está en 3600 (UTC+1); ajústalo a tu zona horaria.

No subas tus credenciales reales al repositorio.

## Ejecutar en Wokwi

1. Abre el proyecto en https://wokwi.com/projects/482255938499269633, o crea uno nuevo y copia `sketch.ino`, `thingProperties.h`, `diagram.json` y `libraries.txt`.
2. Completa los valores de `thingProperties.h`.
3. Pulsa **Start the simulation**.
4. Abre el monitor serie (115200 baudios). Verás la conexión WiFi, la configuración de Arduino Cloud y las respuestas HTTP de Firebase (200 = correcto).
5. Cambia temperatura y humedad en el DHT22 para ver los nuevos valores.

## Librerías

- DHT sensor library for ESPx
- DHT sensor library
- Adafruit Unified Sensor
- ArduinoIoTCloud
- Arduino_ConnectionHandler

## Estructura en Firebase

```
/estaciones/<STATION_ID>/ultima_lectura   (PUT, se sobrescribe)
/estaciones/<STATION_ID>/historial        (POST, se acumula)
```

Cada registro: `{"id_estacion", "temperatura", "humedad", "fecha_hora"}`.

## Ejecutar en hardware real

Cambia `SSID`/`PASS` por tu WiFi, conecta el DHT22 al pin 15 (VCC a 3V3, GND a GND) y compila con Arduino IDE o Arduino Cloud Editor usando una placa ESP32.
