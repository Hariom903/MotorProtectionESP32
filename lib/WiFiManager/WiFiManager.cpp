#include "WiFiManager.h"

WiFiManager::WiFiManager(const char* ssid, const char* password)
    : _ssid(ssid), _password(password), _lastReconnectAttempt(0), _wasConnected(false) {}

void WiFiManager::begin() {
    WiFi.mode(WIFI_STA);
    Serial.printf("[WiFiManager] Connecting to SSID: %s (Non-blocking mode)...\n", _ssid);
    WiFi.begin(_ssid, _password);
    _lastReconnectAttempt = millis();
}

void WiFiManager::update() {
    bool currentlyConnected = (WiFi.status() == WL_CONNECTED);

    if (currentlyConnected && !_wasConnected) {
        _wasConnected = true;
        Serial.println("\n[WiFiManager] Wi-Fi CONNECTED successfully!");
        Serial.printf("[WiFiManager] IP Address: %s\n", WiFi.localIP().toString().c_str());
        Serial.printf("[WiFiManager] Signal Strength (RSSI): %d dBm\n", WiFi.RSSI());
    } else if (!currentlyConnected && _wasConnected) {
        _wasConnected = false;
        Serial.println("[WiFiManager] WARNING: Wi-Fi connection lost!");
    }

    // Non-blocking reconnection logic
    if (!currentlyConnected) {
        unsigned long currentMs = millis();
        if (currentMs - _lastReconnectAttempt >= WIFI_RECONNECT_INTERVAL_MS) {
            _lastReconnectAttempt = currentMs;
            Serial.println("[WiFiManager] Retrying Wi-Fi connection...");
            WiFi.disconnect();
            WiFi.begin(_ssid, _password);
        }
    }
}

bool WiFiManager::isConnected() const {
    return (WiFi.status() == WL_CONNECTED);
}

String WiFiManager::getLocalIP() const {
    if (isConnected()) {
        return WiFi.localIP().toString();
    }
    return "DISCONNECTED";
}
