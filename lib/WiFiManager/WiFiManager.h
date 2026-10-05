#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>
#include <WiFi.h>
#include <Config.h>

class WiFiManager {
public:
    explicit WiFiManager(const char* ssid = WIFI_SSID, const char* password = WIFI_PASSWORD);

    void begin();
    void update(); // Non-blocking check called in main loop
    bool isConnected() const;
    String getLocalIP() const;

private:
    const char* _ssid;
    const char* _password;
    unsigned long _lastReconnectAttempt;
    bool _wasConnected;
};

#endif // WIFI_MANAGER_H
