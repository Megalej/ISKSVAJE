#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

// ====== WIFI PODATKI - ZAMENJAJ ======
const char* ssid = "FRITZ!Box 5530 AY";
const char* password = "93997746293313873849";

// ====== PINI ======
const int RED_LED_PIN   = 4;   // /3 ON, /2 OFF
const int GREEN_LED_PIN = 19;  // /5 ON, /4 OFF
const int BOARD_LED_PIN = 2;   // /11 ON, /10 OFF  (po potrebi spremeni)

WebServer server(80);

// Pretvori stanje pina v tekst
String stanjeLed(int pin) {
  return digitalRead(pin) ? "PRIŽGANA" : "UGASNJENA";
}

// Zgradi glavno HTML stran
String buildPage() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html lang="sl">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>ESP32 LED nadzor</title>
  <style>
    body {
      font-family: Arial, sans-serif;
      background: #111827;
      color: white;
      text-align: center;
      padding: 20px;
    }
    .card {
      max-width: 700px;
      margin: 0 auto;
      background: #1f2937;
      padding: 24px;
      border-radius: 16px;
      box-shadow: 0 0 20px rgba(0,0,0,0.3);
    }
    h1 { margin-bottom: 10px; }
    p { font-size: 18px; }
    .row {
      display: flex;
      gap: 10px;
      justify-content: center;
      flex-wrap: wrap;
      margin: 12px 0;
    }
    a { text-decoration: none; }
    button {
      border: none;
      border-radius: 10px;
      padding: 14px 18px;
      font-size: 16px;
      cursor: pointer;
      color: white;
      min-width: 150px;
    }
    .redOn { background: #dc2626; }
    .redOff { background: #7f1d1d; }
    .greenOn { background: #16a34a; }
    .greenOff { background: #14532d; }
    .blueOn { background: #2563eb; }
    .blueOff { background: #1e3a8a; }
    .status {
      margin-top: 20px;
      text-align: left;
      background: #0f172a;
      padding: 16px;
      border-radius: 12px;
    }
    code {
      background: #374151;
      padding: 2px 6px;
      border-radius: 6px;
    }
  </style>
</head>
<body>
  <div class="card">
    <h1>ESP32 LED nadzor</h1>
    <p>Izberi ukaz:</p>

    <div class="row">
      <a href="/3"><button class="redOn">RDEČA OFF (/3)</button></a>
      <a href="/2"><button class="redOff">RDEČA ON (/2)</button></a>
    </div>

    <div class="row">
      <a href="/5"><button class="greenOn">ZELENA ON (/5)</button></a>
      <a href="/4"><button class="greenOff">ZELENA OFF (/4)</button></a>
    </div>

    <div class="row">
      <a href="/11"><button class="blueOn">PLOŠČICA ON (/11)</button></a>
      <a href="/10"><button class="blueOff">PLOŠČICA OFF (/10)</button></a>
    </div>
)rawliteral";

  html += "<div class='status'>";
  html += "<p><b>Rdeča LED (GPIO 4):</b> " + stanjeLed(RED_LED_PIN) + "</p>";
  html += "<p><b>Zelena LED (GPIO 19):</b> " + stanjeLed(GREEN_LED_PIN) + "</p>";
  html += "<p><b>LED na ploščici:</b> " + stanjeLed(BOARD_LED_PIN) + "</p>";
  html += "<p><b>IP naslov:</b> <code>" + WiFi.localIP().toString() + "</code></p>";
  html += "</div></div></body></html>";

  return html;
}

// Glavna stran
void handleRoot() {
  server.send(200, "text/html; charset=utf-8", buildPage());
}

// Po akciji vrni nazaj na glavno stran
void redirectHome() {
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  Serial.begin(115200);

  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(BOARD_LED_PIN, OUTPUT);

  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(BOARD_LED_PIN, LOW);

  Serial.println("Povezovanje z WiFi omrezjem...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Povezava z WiFi omrezjem je vzpostavljena.");
  Serial.print("IP naslov ESP32 modula je: ");
  Serial.println(WiFi.localIP());

  // Root
  server.on("/", handleRoot);

  // Rdeča LED
  server.on("/3", []() {
    digitalWrite(RED_LED_PIN, HIGH);
    Serial.println("Rdeca LED -> PRIZGANA (/3)");
    redirectHome();
  });

  server.on("/2", []() {
    digitalWrite(RED_LED_PIN, LOW);
    Serial.println("Rdeca LED -> UGASNJENA (/2)");
    redirectHome();
  });

  // Zelena LED
  server.on("/5", []() {
    digitalWrite(GREEN_LED_PIN, HIGH);
    Serial.println("Zelena LED -> PRIZGANA (/5)");
    redirectHome();
  });

  server.on("/4", []() {
    digitalWrite(GREEN_LED_PIN, LOW);
    Serial.println("Zelena LED -> UGASNJENA (/4)");
    redirectHome();
  });

  // LED na ploščici
  server.on("/11", []() {
    digitalWrite(BOARD_LED_PIN, HIGH);
    Serial.println("LED na ploscici -> PRIZGANA (/11)");
    redirectHome();
  });

  server.on("/10", []() {
    digitalWrite(BOARD_LED_PIN, LOW);
    Serial.println("LED na ploscici -> UGASNJENA (/10)");
    redirectHome();
  });

  // Da ne dobis vec "request handler not found"
  server.onNotFound([]() {
    String msg = "Pot ni definirana.\n\nUporabi:\n";
    msg += "/\n/3\n/2\n/5\n/4\n/11\n/10\n";
    server.send(404, "text/plain; charset=utf-8", msg);
  });

  server.begin();
  Serial.println("HTTP streznik zagnan.");
}

void loop() {
  server.handleClient();
}
