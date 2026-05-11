#include <Arduino.h>
#include "WiFi.h"
#include "WebServer.h"

const char* ssid = "FRITZ!Box 5530 AY";
const char* password = "93997746293313873849";

// port 80 je prednastavljeni port za posredovanje html strani
WebServer server(80);  // objekt razreda WebServer (http PORT, 80 je prednastavljeni port oz. vrata)
                       // vrednost porta posredujemo kot argument konstruktorja

uint8_t LED1pin = 2; // 8-bitna celoštevilska spremenljivka
bool LED1status = LOW;

// vsebina HTML strani, ki se bo posredovala iz našega esp32 spletnega strežnika na brskalnik klienta
// tu lahko dodamo tudi CSS
// naša spletna stran bo spravljena v spremenljivki HTML tipa String
String HTML0 = "<!DOCTYPE html>\
<html>\
    <head>\
        <meta charset='UTF-8'>\
        <meta name='viewport' content='width=device-width, initial-scale=1.0, user-scalable=no'>\
        <style>\
            html {font-family: Helvetica; text-align: center;}\
            body {margin-top: 50px;}\
            h1 {color: #444444; margin: 50px auto 30px;}\
            h3 {color: #444444; margin-bottom: 50px;}\
            .gumb {background-color: #3499db; display: block; width: 200px; color: white; padding: 13px 30px; text-decoration: none;}\
            p {font-size: 16px; color: #222222; margin-bottom: 10px;}\
        </style>\
    </head>\
    <body>\
        <h1>ESP32 spletni strežnik</h1>\
        <h3>Priklop na WiFi usmerjevalnik.</h3>\
        <a class='gumb' href='/1'>Prižgi LED</a>\
        <a class='gumb' href='/0'>Ugasni LED</a>\
        <p>Prejet ukaz za izklop LED diode.</p>\
    </body>\
</html>";

String HTML1 = "<!DOCTYPE html>\
<html>\
    <head>\
        <meta charset='UTF-8'>\
        <meta name='viewport' content='width=device-width, initial-scale=1.0, user-scalable=no'>\
        <style>\
            html {font-family: Helvetica; text-align: center;}\
            body {margin-top: 50px;}\
            h1 {color: #444444; margin: 50px auto 30px;}\
            h3 {color: #444444; margin-bottom: 50px;}\
            .gumb {background-color: #3499db; display: block; width: 200px; color: white; padding: 13px 30px; text-decoration: none;}\
            p {font-size: 16px; color: #222222; margin-bottom: 10px;}\
        </style>\
    </head>\
    <body>\
        <h1>ESP32 spletni strežnik</h1>\
        <h3>Priklop na WiFi usmerjevalnik.</h3>\
        <a class='gumb' href='/1'>Prižgi LED</a>\
        <a class='gumb' href='/0'>Ugasni LED</a>\
        <p>Prejet ukaz za vklop LED diode.</p>\
    </body>\
</html>";

String HTML3 = "<!DOCTYPE html>\
<html>\
    <head>\
        <meta charset='UTF-8'>\
        <meta name='viewport' content='width=device-width, initial-scale=1.0, user-scalable=no'>\
        <style>\
            html {font-family: Helvetica; text-align: center;}\
            body {margin-top: 50px;}\
            h1 {color: #444444; margin: 50px auto 30px;}\
            h3 {color: #444444; margin-bottom: 50px;}\
            .gumb {background-color: #3499db; display: block; width: 200px; color: white; padding: 13px 30px; text-decoration: none;}\
            p {font-size: 16px; color: #222222; margin-bottom: 10px;}\
        </style>\
    </head>\
    <body>\
        <h1>ESP32 spletni strežnik</h1>\
        <h3>Priklop na WiFi usmerjevalnik.</h3>\
        <a class='gumb' href='/1'>Prižgi LED</a>\
        <a class='gumb' href='/0'>Ugasni LED</a>\
        <p>HTTP strežnik je zagnan.</p>\
    </body>\
</html>";