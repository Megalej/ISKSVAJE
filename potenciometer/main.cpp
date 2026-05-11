#include <Arduino.h>
// ==========================================
// TO SO PLACEHOLDERJI - ZAMENJAJ Z DEJANSKIMI PODATKI
// ==========================================
const char* WIFI_SSID = "FRITZ!Box 5530 AY";
const char* WIFI_PASSWORD = "93997746293313873849";
const char* NODE_SERVER_IP = "192.168.178.85"; // IP racunalnika, kjer tece test09.js
// ==========================================

int portNumber=8811;

const int nozicaPotenciometra = 34; // številka nožice, ki je povezana s potenciometrom


void setup() {
    // put your setup code here, to run once:
    // tu zapišemo kodo, ki se bo izvedla le enkrat - nastavitve
    Serial.begin(115200);

    Serial.println("Testiranje delovanja potenciometra na nožici 34.");

    // del, ki služi kot indikator, da je koda prenešena na modul
    pinMode(2, OUTPUT); // nožica št. 2 bo delovala kot izhod
    digitalWrite(2, HIGH); // na nožici 2 zapišemo visoko vrednost - LED zasveti
    delay(500); // zakasnitev izvedbe programa za specificiran čas v milisekundah, 1000 ms = 1 s
    digitalWrite(2, LOW); // na nožici 2 zapišemo nizko vrednost - LED ugasne
    delay(500); // zakasnitev izvedbe programa za specificiran čas v milisekundah, 1000 ms = 1 s
    digitalWrite(2, HIGH); // na nožici 2 zapišemo visoko vrednost - LED zasveti
    delay(500); // zakasnitev izvedbe programa za specificiran čas v milisekundah, 1000 ms = 1 s
}