#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "FRITZ!Box 5530 AY"; // ime ruterja
const char* password = "93997746293313873849";

//port 80 je prednastavljenio port za posredovanje html strani

WebServer server(80);  // objekt razreda WebServer(http PORT, 80 je prednastavljeni port oz. vrata)

//tu dolocimo kaj se dogodi ce uporabnik vpise korenski naslov nasega streznika na esp32 modulu, npr. https://192.168.1._/
void handle_root(){ //ce dobimo zahtevo na streznik (request)
  server.send(200,"text/html", "Pozdravljen svet iz esp32"); //streznik poslje klientu odziv
                                                              // string
                                                              // koda 200 predstavlja standardni odziv za uspesno http zahtevo
}

void setup() {
  // put your setup code here, to run once:
  // tu zapišemo kodo, ki se bo izvedla le enkrat = ponavadi nastavitve
  Serial.begin(115200); //hitrost komunikacije preko serijskega protokola

  WiFi.begin(ssid,password);  //pozenemo wifi omrezje - se priklopimo

  while (WiFi.status() != WL_CONNECTED)
  {  
      delay(500);
      Serial.println("Povezovanje z wifi omrezjem");
  }

  Serial.println("Povezava z wifi omrezjem je vzpostavljena");
  Serial.print("IP naslov esp32 modula je: ");
  Serial.println(WiFi.localIP());

  server.on("/", handle_root);  /*ko vpisemo v brskalnik http://192.168.1._/ + Enter = streznik zazna kot "request" 
  sprozi funkcijo handle_root, ki posreduje response send (200, "text/html", "Pozdrav")*/
  server.begin();

  //del, ki sluzi kot indikator, da je koda prenesena na modul
  pinMode(2, OUTPUT); // nožica št. bo delovala kot izhod
  digitalWrite(2, HIGH);  //na nožici 2 zapišemo visoko vrednost = LED zasveti
  delay(500);  //zakasnitev izvedbe programa za specificiran čas v milisekundah, 1000 ms = 1 s
  digitalWrite(2, LOW); //na nožici 2 zapišemo nizko vrednost = LED ugasne
  delay(500);  //zakasnitev izvedbe programa za specificiran čas v milisekundah, 1000 ms = 1 s
  digitalWrite(2, HIGH);  //na nožici 2 zapišemo visoko vrednost = LED zasveti
  delay(500);  //zakasnitev izvedbe programa za specificiran čas v milisekundah, 1000 ms = 1 s
  digitalWrite(2, LOW); //na nožici 2 zapišemo nizko vrednost = LED ugasne
}

void loop() {
  // put your main code here, to run repeatedly:
  // tu zapišemo kodo, ki se bo ponavljajoče izvaja
  server.handleClient();  //spremlja prisotnost klientov in poslusa njihove html zahteve
}
