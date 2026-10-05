#ifndef API_CLIENT_H
#define API_CLIENT_H

#include <Arduino.h>
#include <HTTPClient.h>
#include <WiFi.h>
#include <ArduinoJson.h>
#include <Config.h>

class ApiClient {
public:
    explicit ApiClient(const char* baseUrl = API_BASE_URL,
                       const char* token = API_TOKEN,
                       const char* deviceUid = DEVICE_UID,
                       uint8_t motorId = MOTOR_ID);

    void begin();

    // Sends telemetry readings (voltage, current, temp, motor_status, fault)
    bool sendReadings(const MotorState& state);

    // Sends periodic heartbeat signal
    bool sendHeartbeat(const char* status = "ONLINE");

    String getLastApiStatus() const { return _lastStatus; }

private:
    const char* _baseUrl;
    const char* _token;
    const char* _deviceUid;
    uint8_t _motorId;
    String _lastStatus;

    void handleResponseCode(int httpCode, const String& endpoint);
};

#endif // API_CLIENT_H
