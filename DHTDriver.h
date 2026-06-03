#pragma once
#include <DHTesp.h>
#include "config.h"

class DHTDriver {
public:
    void init() {
        _dht.setup(DHT_PIN, DHTesp::DHT22);
        Serial.printf("[DHT] Initialized on GPIO%d\n", DHT_PIN);
    }

    // Returns true when a fresh reading is available (respects 2 s limit).
    bool read() {
        const uint32_t now = millis();
        if (now - _lastRead < READ_INTERVAL_MS) return false;
        _lastRead = now;

        TempAndHumidity data = _dht.getTempAndHumidity();

        if (_dht.getStatus() != DHTesp::ERROR_NONE) {
            Serial.printf("[DHT] Error: %s\n", _dht.getStatusString());
            return false;
        }
        _temperature = data.temperature;
        _humidity    = data.humidity;
        Serial.printf("[DHT] Temp: %.1f C  Humidity: %.1f %%\n",
                      _temperature, _humidity);
        return true;
    }

    float temperature() const { return _temperature; }
    float humidity()    const { return _humidity;    }

private:
    DHTesp   _dht;
    uint32_t _lastRead    = 0;
    float    _temperature = 0.0f;
    float    _humidity    = 0.0f;
};
