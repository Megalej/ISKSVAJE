#include <Arduino.h>
#include "WiFi.h"
#include "WebServer.h"
#include <WiFiAP.h>

const char* ssid = "ESP32_AP";
const char* password = "12345678";

// port 80 je prednastavljeni port za posredovanje html strani
WebServer server(80);  // objekt razreda WebServer (http PORT, 80 je prednastavljeni port oz. vrata)

uint8_t LED1pin = 2;   // 8-bitna celoštevilska spremenljivka
bool LED1status = LOW;

// vsebina HTML strani, ki se bo posredovala iz našega esp32 spletnega strežnika na brskalnik klienta
// tu lahko dodamo tudi CSS
// naša spletna stran bo spravljena v spremenljivki HTML tipa String
String HTML0 = "<!DOCTYPE html>\n\
<html>\n\
    <head>\n\
        <meta charset='UTF-8'>\n\
        <meta name='viewport' content='width=device-width, initial-scale=1.0, user-scalable=no'>\n\
        <style>\n\
            html {font-family: Helvetica; text-align: center;}\n\
            body {margin-top: 50px;}\n\
            h1 {color: #444444; margin: 50px auto 30px;}\n\
            h3 {color: #444444; margin-bottom: 50px;}\n\
            .gumb {\n\
                background-color: #3498db;\n\
                display: block;\n\
                width: 200px;\n\
                color: white;\n\
                padding: 13px 30px;\n\
                text-decoration: none;\n\
                font-size: 25px;\n\
                margin: 0px auto 35px;\n\
                cursor: pointer;\n\
                border-radius: 8px;\n\
            }\n\
            p {font-size: 16px; color: #222222; margin-bottom: 10px;}\n\
        </style>\n\
    </head>\n\
    <body>\n\
        <h1>ESP32 Web Server</h1>\n\
        <h3>Upravljanje LED diode</h3>\n\
        <p>Stanje LED: IZKLOPLJENA</p>\n\
        <a class='gumb' href='/1'>Vklopi LED</a>\n\
        <a class='gumb' href='/0'>Ugasni LED</a>\n\
        <p>HTTP strežnik je zagnan.</p>\n\
    </body>\n\
</html>";

String HTML1 = "<!DOCTYPE html>\n\
<html>\n\
    <head>\n\
        <meta charset='UTF-8'>\n\
        <meta name='viewport' content='width=device-width, initial-scale=1.0, user-scalable=no'>\n\
        <style>\n\
            html {font-family: Helvetica; text-align: center;}\n\
            body {margin-top: 50px;}\n\
            h1 {color: #444444; margin: 50px auto 30px;}\n\
            h3 {color: #444444; margin-bottom: 50px;}\n\
            .gumb {\n\
                background-color: #3498db;\n\
                display: block;\n\
                width: 200px;\n\
                color: white;\n\
                padding: 13px 30px;\n\
                text-decoration: none;\n\
                font-size: 25px;\n\
                margin: 0px auto 35px;\n\
                cursor: pointer;\n\
                border-radius: 8px;\n\
            }\n\
            p {font-size: 16px; color: #222222; margin-bottom: 10px;}\n\
        </style>\n\
    </head>\n\
    <body>\n\
        <h1>ESP32 Web Server</h1>\n\
        <h3>Upravljanje LED diode</h3>\n\
        <p>Stanje LED: VKLOPLJENA</p>\n\
        <a class='gumb' href='/1'>Vklopi LED</a>\n\
        <a class='gumb' href='/0'>Ugasni LED</a>\n\
        <p>HTTP strežnik je zagnan.</p>\n\
    </body>\n\
</html>";

String HTML2 = "<!DOCTYPE html>\n\
<html>\n\
    <head>\n\
        <meta charset='UTF-8'>\n\
    </head>\n\
    <body>\n\
        <h2>Prejet ukaz za izklop LED diode.</h2>\n\
    </body>\n\
</html>";

String HTML3 = "<!DOCTYPE html>\n\
<html>\n\
    <head>\n\
        <meta charset='UTF-8'>\n\
    </head>\n\
    <body>\n\
        <h2>HTTP strežnik je zagnan. V brskalnik vpišete http://192.168.4.1/1 ali http://192.168.4.1/0, t.j. /1 ali /0</h2>\n\
    </body>\n\
</html>";

// ************************************************************
// Definicija funkcij glede na zahtevo uporabnika ("request")
// ************************************************************

// tu določimo kaj se dogodi, če uporabnik vpiše
// korenski ("root") naslov našega strežnika na esp32 modulu
void handle_root() { // če dobimo zahtevo na strežnik ("request")
    if (LED1status) {
        server.send(200, "text/html", HTML1);
    } else {
        server.send(200, "text/html", HTML0);
    }
}

void handle_led1on() {
    LED1status = HIGH;
    digitalWrite(LED1pin, HIGH);
    Serial.println("GPIO2 Status: ON");
    server.send(200, "text/html", HTML1); // klientu sporočimo, da je zahteva za vklop prejeta
}

void handle_led1off() {
    LED1status = LOW;
    digitalWrite(LED1pin, LOW);
    Serial.println("GPIO2 Status: OFF");
    server.send(200, "text/html", HTML0); // klientu sporočimo, da je zahteva za izklop prejeta
}

void handle_NotFound() { // v primeru, da ne najdemo spletne strani, npr. če vpišemo /abc
    server.send(404, "text/html", "Spletna stran ni bila najdena.");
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