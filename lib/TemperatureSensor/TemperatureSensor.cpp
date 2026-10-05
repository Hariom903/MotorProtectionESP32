#include "TemperatureSensor.h"

TemperatureSensor::TemperatureSensor(uint8_t pin)
    : _pin(pin), _oneWire(pin), _sensors(&_oneWire), _connected(false), _lastValidTemp(25.0f) {}

TemperatureSensor::~TemperatureSensor() {}

void TemperatureSensor::begin() {
    _sensors.begin();
    _sensors.setWaitForConversion(true);
    
    int deviceCount = _sensors.getDeviceCount();
    Serial.printf("[TempSensor] Initialized DS18B20 on GPIO %d. Devices found: %d\n", _pin, deviceCount);
    _connected = (deviceCount > 0);
}

float TemperatureSensor::readTemperature() {
    _sensors.requestTemperatures();
    float tempC = _sensors.getTempCByIndex(0);

    if (tempC == DEVICE_DISCONNECTED_C || tempC < -55.0f || tempC > 125.0f || isnan(tempC)) {
        if (_connected) {
            Serial.println("[TempSensor] ERROR: DS18B20 Disconnected or invalid reading!");
        }
        _connected = false;
        return -999.0f; // Standard error sentinel value
    }

    _connected = true;
    _lastValidTemp = tempC;
    return tempC;
}

bool TemperatureSensor::isConnected() const {
    return _connected;
}
