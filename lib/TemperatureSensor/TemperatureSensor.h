#ifndef TEMPERATURE_SENSOR_H
#define TEMPERATURE_SENSOR_H

#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Config.h>

class TemperatureSensor {
public:
    explicit TemperatureSensor(uint8_t pin = PIN_DS18B20);
    ~TemperatureSensor();

    void begin();
    float readTemperature();
    bool isConnected() const;

private:
    uint8_t _pin;
    OneWire _oneWire;
    DallasTemperature _sensors;
    bool _connected;
    float _lastValidTemp;
};

#endif // TEMPERATURE_SENSOR_H
