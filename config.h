#pragma once

// ── DHT22 ────────────────────────────────────────────────────
#define DHT_PIN        4        // GPIO4 — DATA line
#define DHT_TYPE       DHT22

// ── Access Point credentials ─────────────────────────────────
#define AP_SSID        "TempMonitor"
#define AP_PASSWORD    "sensor123"   // min 8 chars; leave "" for open AP

// ── Static AP IP (self-generated) ────────────────────────────
// Phone browser navigates to http://192.168.10.1
#define AP_IP          IPAddress(192, 168, 10, 1)
#define AP_GATEWAY     IPAddress(192, 168, 10, 1)
#define AP_SUBNET      IPAddress(255, 255, 255, 0)

// ── Web server ───────────────────────────────────────────────
#define HTTP_PORT      80

// ── Read interval ────────────────────────────────────────────
#define READ_INTERVAL_MS   2000   // DHT22 minimum = 2 s

// ── Serial baud ──────────────────────────────────────────────
#define SERIAL_BAUD    115200
