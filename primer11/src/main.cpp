#include <Arduino.h>
#include "WiFi.h"
#include "WebServer.h"
#include "WebSocketsServer.h" //knjiznjica za spletne vticnike

const char* ssid = "FRITZ!Box 5530 AY";
const char* password = "93997746293313873849";

WebServer server (80);

// na vratih 81 ustvarimo streznik spletnih vticnikov web sockets serverjev

WebSocketsServer webSocket = WebSocketsServer(81);

uint8_t LED1pin = 2; //8 bitna celostevilska spremenljivka
bool LED1status = LOW; //bool spremenljivka za stanje na pinu


// vsebina HTML strani, ki se bo posredovala iz nasega esp32 spletnega streznika na 
// brskalnik klienta, tu lahko dodamo tudi CSS
// nasa spletna stran bo spravljena v spremenljivki HTML tipa string
String HTML0 = "<!DOCTYPE html>\n\
<html lang='sl'>\n\
<head>\n\
    <meta charset='UTF-8'>\n\
    <meta name='viewport' content='width=device-width, initial-scale=1.0'>\n\
    <title>esp32</title>\n\
</head>\n\
<body>\n\
    <h2>Primer s spletnim vticnikom WebSocket na portu 81.</h2>\n\
    <button onclick='prizgi1()'>Prizgi LED</button>\n\
    <button onclick='ugasni1()'>Ugasni LED</button>\n\
    <script>\n\
        let povezava = new WebSocket('ws://192.168.178.81:81/');\n\
    function prizgi1(){\n\
        povezava.send('1');\n\
    }\n\
        function ugasni1(){\n\
        povezava.send('0');\n\
    }\n\
    </script>\n\
</body>\n\
</html>";

void handle_root(){
  server.send(200, "text/html;charset=utf-8", HTML0);
}

void handle_NotFound() {
  server.send(200, "text/html", "Spletna stran ni bila najdena."); //klientu sporocimo da zahtevanje spletne strani nismo nasli na nasem strezniku
}

//***********************************************
//definicija funkcije websocket event, ki se izvede vedno ko dobimo sporocilo preko spletnega vticnika
//***********************************************

void onWebSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
  //dolocimo funkcionalnost glede na tip dogodka na spletnem vticniku

  switch(type) {
    case WStype_DISCONNECTED:
      Serial.printf("[%u] Klient odklopljen! \n", num);
      break;
    case WStype_CONNECTED:
      {
        IPAddress ip = webSocket.remoteIP(num);
        Serial.printf("[%u] Klient povezan iz IP naslova ", num);
        Serial.println(ip.toString());
      }
      break;
    
    case WStype_TEXT:
      {
        Serial.printf("[%u] Prejeto sporocilo> %s \n", num, payload); //izpisemo na serijski monitor da smo prejeli sporocilo in njegovo vsebino
        String znak = String((char)payload[0]);

        Serial.println(znak); //izpisemo vsebino sporocila

      if(znak == "1")
      {
        digitalWrite(LED1pin, HIGH);
      }

      if(znak == "0")
      {
        digitalWrite(LED1pin, LOW);
      }
      }
    default:
      break;
    }
}

void setup() {
  // put your setup code here, to run once:
  // tu zapišemo kodo, ki se izvede le enkrat - nastavitve
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid,password);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.println("Povezovanje z WiFi omrežjem...");
  }

  Serial.println("Povezava z WiFi omrežjem je vzpostavljena");
  Serial.print("IP naslov esp32 modula je: ");
  Serial.println(WiFi.localIP());

  server.on("/", handle_root);
  server.onNotFound(handle_NotFound); // v primeru da spletne strani ni na strezniku
  server.begin();

  //pozenemo web socket streznik

  webSocket.begin();
  webSocket.onEvent(onWebSocketEvent);

  pinMode(2, OUTPUT);
  pinMode(4,OUTPUT);
  digitalWrite(2, HIGH); // na nožici 2 zapišemo visoko vrednost - LED zasveti
  delay(500);
  digitalWrite(4, LOW);
  delay(500); // zakasnitev izvedbe programa za specificiran čas v milisekundah, 1000 ms = 1 s
  digitalWrite(2, HIGH); // na nožici 2 zapišemo nizko vrednost - LED ugasne
  delay(500); // zakasnitev izvedbe programa za specificiran čas v milisekundah, 1000 ms = 1 s
  digitalWrite(4, LOW);
}


void loop() {
  server.handleClient();

  webSocket.loop();
}