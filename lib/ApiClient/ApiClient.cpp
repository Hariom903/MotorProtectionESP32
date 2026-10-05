#include "ApiClient.h"

ApiClient::ApiClient(const char* baseUrl, const char* token, const char* deviceUid, uint8_t motorId)
    : _baseUrl(baseUrl), _token(token), _deviceUid(deviceUid), _motorId(motorId), _lastStatus("IDLE") {}

void ApiClient::begin() {
    _lastStatus = "INITIALIZED";
    Serial.printf("[ApiClient] Configured Target API: %s (Device: %s, Motor ID: %d)\n",
                  _baseUrl, _deviceUid, _motorId);
}

void ApiClient::handleResponseCode(int httpCode, const String& endpoint) {
    if (httpCode > 0) {
        if (httpCode == HTTP_CODE_OK || httpCode == HTTP_CODE_CREATED) {
            _lastStatus = "OK (" + String(httpCode) + ")";
            Serial.printf("[ApiClient] SUCCESS [%s]: HTTP %d\n", endpoint.c_str(), httpCode);
        } else if (httpCode == HTTP_CODE_BAD_REQUEST) {
            _lastStatus = "BAD_REQUEST (400)";
            Serial.printf("[ApiClient] ERROR [%s]: HTTP 400 Bad Request\n", endpoint.c_str());
        } else if (httpCode == HTTP_CODE_UNAUTHORIZED) {
            _lastStatus = "UNAUTHORIZED (401)";
            Serial.printf("[ApiClient] ERROR [%s]: HTTP 401 Unauthorized (Check API Token!)\n", endpoint.c_str());
        } else if (httpCode == HTTP_CODE_NOT_FOUND) {
            _lastStatus = "NOT_FOUND (404)";
            Serial.printf("[ApiClient] ERROR [%s]: HTTP 404 Endpoint Not Found\n", endpoint.c_str());
        } else if (httpCode >= 500) {
            _lastStatus = "SERVER_ERROR (" + String(httpCode) + ")";
            Serial.printf("[ApiClient] ERROR [%s]: HTTP %d Server Error\n", endpoint.c_str(), httpCode);
        } else {
            _lastStatus = "HTTP " + String(httpCode);
            Serial.printf("[ApiClient] RESPONSE [%s]: HTTP %d\n", endpoint.c_str(), httpCode);
        }
    } else {
        _lastStatus = "CONN_TIMEOUT (" + String(httpCode) + ")";
        Serial.printf("[ApiClient] ERROR [%s]: HTTP Request Failed / Connection Timeout: %s\n",
                      endpoint.c_str(), HTTPClient::errorToString(httpCode).c_str());
    }
}

bool ApiClient::sendReadings(const MotorState& state) {
    if (WiFi.status() != WL_CONNECTED) {
        _lastStatus = "WIFI_OFFLINE";
        return false;
    }

    HTTPClient http;
    String fullUrl = String(_baseUrl) + String(API_READINGS_ENDPOINT);

    http.begin(fullUrl);
    http.setTimeout(API_TIMEOUT_MS);
    http.addHeader("Content-Type", "application/json");

    if (strlen(_token) > 0) {
        String authHeader = "Bearer " + String(_token);
        http.addHeader("Authorization", authHeader);
    }

    // Build JSON Payload
    JsonDocument doc;
    doc["device_uid"] = _deviceUid;
    doc["motor_id"] = _motorId;
    doc["voltage"] = serialized(String(state.voltage, 2));
    doc["current"] = serialized(String(state.current, 2));
    doc["temperature"] = serialized(String(state.temperature, 1));
    doc["motor_status"] = state.motorRunning ? "ON" : "OFF";

    if (state.faultType == FaultType::NO_FAULT) {
        doc["fault"] = nullptr;
    } else {
        doc["fault"] = faultTypeToString(state.faultType);
    }

    String payload;
    serializeJson(doc, payload);

    Serial.printf("[ApiClient] POST Readings -> %s\nPayload: %s\n", fullUrl.c_str(), payload.c_str());
    int httpCode = http.POST(payload);

    handleResponseCode(httpCode, API_READINGS_ENDPOINT);
    http.end();

    return (httpCode == HTTP_CODE_OK || httpCode == HTTP_CODE_CREATED);
}

bool ApiClient::sendHeartbeat(const char* status) {
    if (WiFi.status() != WL_CONNECTED) {
        _lastStatus = "WIFI_OFFLINE";
        return false;
    }

    HTTPClient http;
    String fullUrl = String(_baseUrl) + String(API_HEARTBEAT_ENDPOINT);

    http.begin(fullUrl);
    http.setTimeout(API_TIMEOUT_MS);
    http.addHeader("Content-Type", "application/json");

    if (strlen(_token) > 0) {
        String authHeader = "Bearer " + String(_token);
        http.addHeader("Authorization", authHeader);
    }

    JsonDocument doc;
    doc["device_uid"] = _deviceUid;
    doc["status"] = status;

    String payload;
    serializeJson(doc, payload);

    Serial.printf("[ApiClient] POST Heartbeat -> %s | Payload: %s\n", fullUrl.c_str(), payload.c_str());
    int httpCode = http.POST(payload);

    handleResponseCode(httpCode, API_HEARTBEAT_ENDPOINT);
    http.end();

    return (httpCode == HTTP_CODE_OK || httpCode == HTTP_CODE_CREATED);
}
