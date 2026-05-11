#include <Arduino.h>
#include <WiFi.h>

const char* ssid = "FRITZ!Box 5530 AY"; // ime ruterja

const char* password = "9399774629331349";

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

}
