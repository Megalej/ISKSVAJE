#include <Arduino.h>
#include <WiFi.h>
#include <WebSocketsClient.h>

const char* ssid = "FRITZ!Box 5530 AY";
const char* password = "93997746293313873849";

const char* serverIP = "192.168.178.85";
const int portNumber = 8811;

const int nozicaFotoupornika = 32;
const int LED_PIN = 2;

int vrednostFotoupornika;
String dataString;

WebSocketsClient webSocket;

void webSocketEvent(WStype_t type, uint8_t* payload, size_t length) {
    switch (type) {
        case WStype_DISCONNECTED:
            Serial.println("WebSocket povezava prekinjena.");
            break;

        case WStype_CONNECTED:
            Serial.println("WebSocket povezava vzpostavljena.");
            break;

        case WStype_TEXT: {
            String sporocilo = (char*)payload;
            Serial.print("Prejeto sporocilo: ");
            Serial.println(sporocilo);

            if (sporocilo.indexOf("\"tipSporocila\":\"LED\"") >= 0) {
                if (sporocilo.indexOf("\"vrednost\":1") >= 0) {
                    digitalWrite(LED_PIN, HIGH);
                } else if (sporocilo.indexOf("\"vrednost\":0") >= 0) {
                    digitalWrite(LED_PIN, LOW);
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

    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.println("Povezovanje z WiFi omrezjem...");
    }

    Serial.println("Povezava z WiFi omrezjem je vzpostavljena.");
    Serial.print("IP naslov ESP32 modula je: ");
    Serial.println(WiFi.localIP());

    pinMode(LED_PIN, OUTPUT);

    digitalWrite(LED_PIN, HIGH);
    delay(500);
    digitalWrite(LED_PIN, LOW);
    delay(500);
    digitalWrite(LED_PIN, HIGH);
    delay(500);
    digitalWrite(LED_PIN, LOW);

    webSocket.begin(serverIP, portNumber, "/");
    webSocket.onEvent(webSocketEvent);
    webSocket.setReconnectInterval(5000);

    Serial.println(WiFi.localIP());
    Serial.println(WiFi.getMode());
}

void loop() {
    webSocket.loop();

    vrednostFotoupornika = analogRead(nozicaFotoupornika);
    Serial.println(vrednostFotoupornika);

    dataString = "{\"tipSporocila\":\"fotoupornik\",\"pin\":32,\"vrednost\":";
    dataString = dataString + String(vrednostFotoupornika) + "}";

    webSocket.sendTXT(dataString);

    delay(100);
}