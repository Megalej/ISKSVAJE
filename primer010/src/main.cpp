#include <Arduino.h>
#include <WiFi.h>
#include <WebSocketsClient.h>
#include <ArduinoJson.h>

// ==========================================
// TO SO PLACEHOLDERJI - ZAMENJAJ Z DEJANSKIMI PODATKI
// ==========================================
const char* WIFI_SSID = "FRITZ!Box 5530 AY";
const char* WIFI_PASSWORD = "93997746293313873849";
const char* NODE_SERVER_IP = "192.168.178.85"; // IP racunalnika, kjer tece test09.js
// ==========================================

int portNumber=8811;

bool trenutnoStanje; // trenutno stanje na našem vhodnem pinu (18), ki je povezan s tipko
const int BUTTON_PIN = 18; // številka nožice, ki je povezana s tipko

String dataString;

const uint16_t NODE_SERVER_WS_PORT = 8811;
const uint8_t LED_PIN = 2;

WebSocketsClient webSocket;

void blinkStart() {
  digitalWrite(LED_PIN, HIGH);
  delay(300);
  digitalWrite(LED_PIN, LOW);
  delay(300);
  digitalWrite(LED_PIN, HIGH);
  delay(300);
  digitalWrite(LED_PIN, LOW);
}

void connectToWiFi() {
  Serial.print("Povezovanje na WiFi: ");
  Serial.println(WIFI_SSID);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi povezava uspesna.");
  Serial.print("IP ESP32: ");
  Serial.println(WiFi.localIP());
}

void webSocketEvent(WStype_t type, uint8_t * payload, size_t length) {
  switch (type) {

    case WStype_DISCONNECTED:
      Serial.println("WebSocket prekinjen.");
      break;

    case WStype_CONNECTED:
      Serial.println("WebSocket povezan na Node.js strežnik.");
      break;

    case WStype_TEXT: {
      StaticJsonDocument<256> doc;

      DeserializationError error = deserializeJson(doc, payload, length);
      if (error) {
        Serial.print("Napaka pri JSON: ");
        Serial.println(error.c_str());
        return;
      }

      const char* tip = doc["tipSporočila"] | "";
      int pin = doc["pin"] | -1;
      int vrednost = doc["vrednost"] | -1;

      Serial.print("Prejeto sporocilo: ");
      Serial.write(payload, length);
      Serial.println();

      if (strcmp(tip, "LED") == 0 && pin == LED_PIN) {
        if (vrednost == 1) {
          digitalWrite(LED_PIN, HIGH);
          Serial.println("LED VKLOPLJENA");
        } else if (vrednost == 0) {
          digitalWrite(LED_PIN, LOW);
          Serial.println("LED IZKLOPLJENA");
        }
      }

      break;
    }

    default:
      break;
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  blinkStart();
  connectToWiFi();

  webSocket.begin(NODE_SERVER_IP, NODE_SERVER_WS_PORT, "/");
  webSocket.onEvent(webSocketEvent);
  webSocket.setReconnectInterval(5000);

  Serial.println("ESP32 pripravljen.");
}

void loop() {
  webSocket.loop();

  trenutnoStanje = digitalRead(BUTTON_PIN); // preberemo stanje na nožici 18 in ga shranimo v spremenljivko
  Serial.println(trenutnoStanje);

if (trenutnoStanje == HIGH) { // če je stanje na nožici 18 visoko, to pomeni, da je tipka pritisnjena
  dataString = R"("tipSporocila:"tipka","pin":18,"vrednost":1});  // R"(...)";
} else { // sicer je stanje na nožici 18 nizko, kar pomeni, da tipka ni pritisnjena
  dataString = R"("tipSporocila:"tipka","pin":18,"vrednost":1});  // R"(...)";
  webSocket.sendTXT(dataString);
}
}
