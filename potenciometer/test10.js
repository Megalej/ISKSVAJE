"use strict";

const express = require("express");
const http = require("http");
const path = require("path");
const ip = require("ip");
const { WebSocketServer, WebSocket } = require("ws");

const HTTP_PORT = 8080;       // HTML stran
const BROWSER_WS_PORT = 8888; // brskalnik -> node
const ESP32_WS_PORT = 8811;   // esp32 -> node

const app = express();
const server = http.createServer(app);

app.get("/", function (req, res) {
    res.sendFile(path.join(__dirname, "test10.html"));
});

server.listen(HTTP_PORT, () => {
    console.log("Strežnik je zagnan");
    console.log("IP=" + ip.address());
    console.log("HTTP strežnik teče na: http://" + ip.address() + ":" + HTTP_PORT);
});

const wss1 = new WebSocketServer({ port: BROWSER_WS_PORT });
const wss2 = new WebSocketServer({ port: ESP32_WS_PORT });

// funkcija za posredovanje sporočil vsem aktivnim klientom na vtičniku wss1 - port 8888
wss1.broadcast = function broadcast(data) {
    wss1.clients.forEach(function each(client) {
        if (client.readyState === WebSocket.OPEN) {
            client.send(data);
        }
    });
};

// funkcija za posredovanje sporočil vsem aktivnim klientom na vtičniku wss2 - port 8811
wss2.broadcast = function broadcast(data) {
    wss2.clients.forEach(function each(client) {
        if (client.readyState === WebSocket.OPEN) {
            client.send(data);
        }
    });
};

// browser priključen na wss1, vrata 8888
wss1.on("connection", function (ws, req) {
    console.log("Brskalnik se je povezal z dvosmerno povezavo prek vrat oz. vtičnika 8888.");

    ws.on("message", function (msgString) {
        msgString = msgString.toString();
        console.log("Sporočilo prejeto iz brskalnika, vsebina: " + msgString);

        try {
            let msg = JSON.parse(msgString);

            switch (msg.tipSporocila) {
                case "LED":
                    funkcijaLED(msg);
                    ws.send(JSON.stringify({
                        status: "OK",
                        opis: "Sporocilo posredovano ESP32",
                        sporocilo: msg
                    }));
                    break;

                default:
                    ws.send(JSON.stringify({
                        status: "NAPAKA",
                        opis: "Nepodprt tip sporocila"
                    }));
                    break;
            }
        } catch (err) {
            console.log("Napaka pri JSON iz brskalnika: " + err.message);
            ws.send(JSON.stringify({
                status: "NAPAKA",
                opis: "Neveljaven JSON"
            }));
        }
    });

    ws.on("close", function () {
        console.log("Brskalnik je prekinil povezavo.");
    });
});

// esp32 priključen na wss2, vrata 8811
wss2.on("connection", function (ws, req) {
    console.log("ESP32 se je povezal z dvosmerno povezavo prek vrat oz. vtičnika 8811.");

    ws.on("message", function (msgString) {
        msgString = msgString.toString();
        console.log("Sporočilo iz ESP32 prejeto, vsebina: " + msgString);

        try {
            let msg = JSON.parse(msgString);

            switch (msg.tipSporocila) {
                case "tipka":
                    funkcijaTipka(msg);
                    break;

                default:
                    console.log("Nepodprt tip sporocila iz ESP32: " + msg.tipSporocila);
                    break;
            }
        } catch (err) {
            console.log("Napaka pri JSON iz ESP32: " + err.message);
            console.log("Neveljavno sporocilo iz ESP32: " + msgString);
        }
    });

    ws.on("close", function () {
        console.log("ESP32 je prekinil povezavo.");
    });
});

function funkcijaTipka(msg) {
    wss1.broadcast(JSON.stringify(msg));
    console.log("Posredovano browserju: " + JSON.stringify(msg));
}

function funkcijaLED(msg) {
    wss2.broadcast(JSON.stringify(msg)); // posreduj vsem ESP32 modulom
    console.log("Posredovano ESP32: " + JSON.stringify(msg));
}

console.log("Node.js WebSocket strežnik je zagnan.");
console.log("IP naslov strežnika:", ip.address());
console.log("HTTP port:", HTTP_PORT);
console.log("Browser WS port:", BROWSER_WS_PORT);
console.log("ESP32 WS port:", ESP32_WS_PORT);