#include <Arduino.h>
#include "WiFi.h"
#include "WebServer.h"
#include <WiFiAP.h>

const char* ssid = "ESP32_AP";
const char* password = "12345678";

// port 80 je prednastavljeni port za posredovanje html strani
WebServer server(80);  // objekt razreda WebServer (http PORT, 80 je prednastavljeni port oz. vrata)

// vsebina HTML strani, ki se bo posredovala iz našega esp32 spletnega strežnika na brskalnik klienta
// tu lahko dodamo tudi CSS
// naša spletna stran bo spravljena v spremenljivki HTML tipa String
String HTML = "<!DOCTYPE html>\n\
<html>\n\
    <head>\n\
        <meta charset='UTF-8'>\n\
        <title>ESP32 Web Server</title>\n\
    </head>\n\
    <body>\n\
        <h1>Pozdravljen svet na križišču tehnologij!</h1>\n\
    </body>\n\
</html>";

// tu določimo kaj se dogodi, če uporabnik vpiše
// korenski ("root") naslov našega strežnika na esp32 modulu
void handle_root() { // če dobimo zahtevo na strežnik ("request")
    server.send(200, "text/html", HTML); // strežnik klientu pošlje kot odziv, t.j. "response"
}

void setup() {
    // tu zapišemo kodo za nastavitev, koda bo izvedena le enkrat:

    // poženemo komunikacijo preko serijskega protokola
    Serial.begin(115200);

    // Vzpostavitev programske dostopne točke - "Soft Access Point AP"
    // ESP32 se spremeni v dostopno točko
    WiFi.softAP(ssid, password);
    delay(100);

    Serial.println("Vzpostavitev programske dostopne tocke na ESP32");
    Serial.print("IP naslov esp32 dostopne tocke je: ");
    Serial.println(WiFi.softAPIP());

    server.on("/", handle_root); // ko vpišemo IP naslov v brskalnik, pokličemo funkcijo handle_root
    server.begin(); // zagon strežnika
    Serial.println("HTTP streznik je zagnan, vpisite IP naslov v brskalnik.");
    Serial.print("IP naslov esp32 dostopne tocke je: ");
    Serial.println(WiFi.softAPIP());

    // del, ki služi kot indikator, da je koda prenesena na modul
    pinMode(2, OUTPUT); // nožica št. 2 bo delovala kot izhod
    digitalWrite(2, HIGH); // na nožici 2 zapišemo visoko vrednost - LED zasveti
    delay(750); // zakasnitev izvedbe programa za specificiran čas v milisekundah, 1000 ms = 1 s
    digitalWrite(2, LOW); // na nožici 2 zapišemo nizko vrednost - LED ugasne
    delay(750);
    digitalWrite(2, HIGH);
    delay(750);
    digitalWrite(2, LOW);
}

void loop() {
    // tu zapišemo kodo, ki se ponavljajoče izvaja:
    server.handleClient(); // spremlja prisotnost klientov in posluša njihove HTML zahteve ("request")
    delay(4); // za večjo stabilnost delovanja
}