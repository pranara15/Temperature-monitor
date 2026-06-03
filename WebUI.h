#pragma once
#include <WiFi.h>
#include "config.h"

// Lightweight HTTP server built on the ESP32 core WiFiServer.
// No external library needed — WiFiServer is part of WiFi.h.

static const char HTML_PAGE[] PROGMEM = R"rawhtml(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Temperature Monitor</title>
  <style>
    *{box-sizing:border-box;margin:0;padding:0}
    body{font-family:-apple-system,BlinkMacSystemFont,'Segoe UI',sans-serif;
         background:linear-gradient(135deg,#1a1a2e,#16213e,#0f3460);
         min-height:100vh;display:flex;flex-direction:column;
         align-items:center;justify-content:center;color:#fff;padding:20px}
    h1{font-size:1.4rem;font-weight:300;letter-spacing:4px;
       text-transform:uppercase;opacity:.8;margin-bottom:40px}
    .cards{display:flex;gap:20px;flex-wrap:wrap;justify-content:center}
    .card{background:rgba(255,255,255,.08);border:1px solid rgba(255,255,255,.15);
          border-radius:20px;padding:32px 40px;text-align:center;min-width:160px}
    .card .icon{font-size:2.5rem;margin-bottom:12px}
    .card .value{font-size:3rem;font-weight:700;line-height:1;
                 background:linear-gradient(90deg,#e0f7fa,#80deea);
                 -webkit-background-clip:text;-webkit-text-fill-color:transparent}
    .card.hum .value{background:linear-gradient(90deg,#f3e5f5,#ce93d8);
                     -webkit-background-clip:text;-webkit-text-fill-color:transparent}
    .card .unit{font-size:1rem;opacity:.6;margin-top:6px}
    .card .label{font-size:.75rem;letter-spacing:2px;text-transform:uppercase;
                 opacity:.5;margin-top:14px}
    .status{margin-top:36px;font-size:.75rem;opacity:.4;letter-spacing:1px}
    .dot{display:inline-block;width:8px;height:8px;background:#69f0ae;
         border-radius:50%;margin-right:6px;animation:pulse 1.5s ease-in-out infinite}
    @keyframes pulse{0%,100%{opacity:1}50%{opacity:.3}}
  </style>
</head>
<body>
  <h1>Temperature Monitor</h1>
  <div class="cards">
    <div class="card">
      <div class="icon">&#127777;</div>
      <div class="value" id="temp">--</div>
      <div class="unit">&#176;C</div>
      <div class="label">Temperature</div>
    </div>
    <div class="card hum">
      <div class="icon">&#128167;</div>
      <div class="value" id="hum">--</div>
      <div class="unit">%</div>
      <div class="label">Humidity</div>
    </div>
  </div>
  <div class="status"><span class="dot"></span>Live &mdash; updates every 3s</div>
  <script>
    async function refresh(){
      try{
        const r=await fetch('/data');
        const d=await r.json();
        document.getElementById('temp').textContent=d.temperature.toFixed(1);
        document.getElementById('hum').textContent=d.humidity.toFixed(1);
      }catch(e){}
    }
    refresh();setInterval(refresh,3000);
  </script>
</body>
</html>
)rawhtml";

class WebUI {
public:
    WebUI() : _server(HTTP_PORT) {}

    void init() {
        _server.begin();
        Serial.printf("[Web] Listening on http://%s:%d\n",
                      AP_IP.toString().c_str(), HTTP_PORT);
    }

    void update(float temp, float hum) {
        _temp = temp;
        _hum  = hum;
    }

    // Call from loop() — handles one client per iteration (non-blocking).
    void handle() {
        WiFiClient client = _server.available();
        if (!client) return;

        const uint32_t timeout = millis() + 2000;
        String requestLine;

        // Read first line of HTTP request
        while (client.connected() && millis() < timeout) {
            if (client.available()) {
                const char c = client.read();
                if (c == '\n') break;
                if (c != '\r') requestLine += c;
            }
        }

        // Drain remaining headers
        while (client.connected() && millis() < timeout) {
            if (client.available()) {
                const char c = client.read();
                if (c == '\n') {
                    // blank line = end of headers
                    if (requestLine.length() == 0) break;
                    requestLine = "";
                } else if (c != '\r') {
                    requestLine += c;
                }
            }
        }

        // Route request
        if (requestLine.indexOf("GET /data") >= 0) {
            sendJSON(client);
        } else {
            sendHTML(client);
        }

        client.stop();
    }

private:
    WiFiServer _server;
    float      _temp = 0.0f;
    float      _hum  = 0.0f;

    void sendHTML(WiFiClient &client) {
        const String body = FPSTR(HTML_PAGE);
        client.print(F("HTTP/1.1 200 OK\r\n"
                       "Content-Type: text/html\r\n"
                       "Connection: close\r\n\r\n"));
        client.print(body);
    }

    void sendJSON(WiFiClient &client) {
        char buf[64];
        snprintf(buf, sizeof(buf),
                 "{\"temperature\":%.2f,\"humidity\":%.2f}",
                 _temp, _hum);
        client.print(F("HTTP/1.1 200 OK\r\n"
                       "Content-Type: application/json\r\n"
                       "Cache-Control: no-cache\r\n"
                       "Connection: close\r\n\r\n"));
        client.print(buf);
    }
};
