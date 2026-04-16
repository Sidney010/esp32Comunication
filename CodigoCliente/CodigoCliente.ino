// ——————————————————————————————————————————————
//  ESP32 Client - DHT1 -> Envio HTTP
// ——————————————————————————————————————————————
#include <WiFi.h>
#include <WebServer.h>
#include <HTTPClient.h>  
#include "DHT.h"

//DHT
#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// WiFi
const char* ssid      = "IoT-B08";
const char* password  = "12345678";

// Servidor (ESP32 #1)
const char* serverIP = "192.168.0.112";

// Controle
unsigned long lastSend = 0;
const long interval = 10000;

bool wifiConnected = false;

// ——————————————————————————————————————————————
//  WiFi
// ——————————————————————————————————————————————

bool connectWiFi () {

  Serial.println("\n[WiFi] Resetando interface ...");

  WiFi.disconnect(true);
  delay(1000);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.println("[WiFi] Conectando...");
  Serial.print("[WiFI] SSID: ");
  Serial.print(ssid);

  int tentativas = 0;

  while (WiFi.status() != WL_CONNECTED && tentativas < 20) {
    delay(500);
    Serial.print(".");
    tentativas++;
  }

  if (WiFi.status() == WL_CONNECTED) {

    Serial.println("\n[WiFi] conectado!");
    Serial.print("[WiFi] IP: ");
    Serial.println(WiFi.localIP());

    return true;
  } else {

    Serial.println("\n[WiFi] Falha na conexão.");
    return false;
  }
}

// ——————————————————————————————————————————————
//  Envio HTTP
// ——————————————————————————————————————————————
void sendData(float temp, float hum) {
  HTTPClient http;

  String url = "http://" + String(serverIP) +
               "/update?temp=" + String(temp, 1)+
                "&hum=" + String(hum, 1);
  Serial.println("[HTTP] Enviando:");
  Serial.println(url);

  http.begin(url);
  http.setTimeout(3000);

  int httpCode = http.GET();

  if (httpCode > 0){
    Serial.print("[HTTP] Código: ");
    Serial.println(httpCode);

    String payload = http.getString();
    Serial.print("[HTTP] Resposta: ");
    Serial.println(payload);
  
  } else {

    Serial.print("[HTTP] Erro: ");
    Serial.println(httpCode);
  }


  http.end();
}

// ——————————————————————————————————————————————
//  Setup
// ——————————————————————————————————————————————
void setup(){
  Serial.begin(115200);
  delay(2000);

  Serial.println("\n[BOOT] Inicializando DHT Client...");

  dht.begin();

  wifiConnected = connectWiFi();

}

// ——————————————————————————————————————————————
// Loop
// ——————————————————————————————————————————————

void loop(){

  // Reconexão WoFo
  if (WiFi.status() != WL_CONNECTED){

    if (wifiConnected) {
      Serial.println("[WiFi] Conexão perdida!");
      wifiConnected = false;
    }

    delay(2000);
    wifiConnected = connectWiFi();
    return;
  }

  //Envio periódico (sem delay travando)
  unsigned long currentMillis = millis();

  if (currentMillis - lastSend >= interval){
    
    lastSend = currentMillis;

    float temp = dht.readTemperature();
    float hum  = dht.readHumidity();

    if( isnan(temp) || isnan(hum)){
      Serial.println("[DHT] Falha na leitura !");
      return;
    }

    Serial.print("[DHT] Temp: ");
    Serial.print(temp);
    Serial.print(" °C | Umidade: ");
    Serial.println(hum);

    sendData(temp,hum);  
  }
}