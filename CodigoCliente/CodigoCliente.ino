// ——————————————————————————————————————————————
//  ESP32 Client - DHT1 -> Envio HTTP
// ——————————————————————————————————————————————
#include <WiFi.h>
#include <WebServer.h>
#include "DHT.h"

//DHT
#define DHTPIN4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// WiFi
const char* ssid      = "IoT-B08";
const char* password  = "12345678";

// Servidor (ESP32 #1)
const char* serverIP = 