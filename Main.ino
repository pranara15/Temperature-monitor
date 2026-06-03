#include <Arduino.h>
#include <WiFi.h>
#include "config.h"
#include "DHTDriver.h"
#include "WebUI.h"

// ── Module instances ──────────────────────────────────────────
static DHTDriver dht;
static WebUI     webUI;

// ── Access Point setup ────────────────────────────────────────
static void startAP() {
    WiFi.mode(WIFI_AP);

    // Apply custom static IP before softAP()
    WiFi.softAPConfig(AP_IP, AP_GATEWAY, AP_SUBNET);

    const bool ok = WiFi.softAP(AP_SSID, AP_PASSWORD);
    if (!ok) {
        Serial.println("[WiFi] softAP() failed — check credentials (min 8 chars)");
        return;
    }

    Serial.printf("[WiFi] AP  SSID    : %s\n", AP_SSID);
    Serial.printf("[WiFi] AP  Password: %s\n", AP_PASSWORD);
    Serial.printf("[WiFi] AP  IP      : %s\n", WiFi.softAPIP().toString().c_str());
    Serial.println("[WiFi] Open your phone browser -> http://" + WiFi.softAPIP().toString());
}

// ── Arduino setup ─────────────────────────────────────────────
void setup() {
    Serial.begin(SERIAL_BAUD);
    delay(200);
    Serial.println("\n=== Temperature Monitor (ESP32 AP mode) ===");

    dht.init();
    startAP();
    webUI.init();
}

// ── Arduino loop ──────────────────────────────────────────────
void loop() {
    // Attempt a sensor read (internally rate-limited to READ_INTERVAL_MS)
    if (dht.read()) {
        webUI.update(dht.temperature(), dht.humidity());
    }

    // Serve pending HTTP requests
    webUI.handle();
}
