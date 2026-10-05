#include "CurrentSensor.h"

CurrentSensor::CurrentSensor(uint8_t pin, float sensitivity, float zeroOffsetV)
    : _pin(pin), _sensitivity(sensitivity), _zeroOffsetV(zeroOffsetV) {}

void CurrentSensor::begin() {
    pinMode(_pin, INPUT);
    analogSetPinAttenuation(_pin, ADC_11db);
    Serial.printf("[CurrentSensor] Initialized on GPIO %d (Sensitivity: %.3f V/A, ZeroOffset: %.3f V)\n",
                  _pin, _sensitivity, _zeroOffsetV);
}

float CurrentSensor::readPinVoltageAverage(uint16_t samples) {
    uint32_t sum = 0;
    for (uint16_t i = 0; i < samples; i++) {
        sum += analogRead(_pin);
        delayMicroseconds(100);
    }
    float rawAdcAvg = static_cast<float>(sum) / samples;
    return (rawAdcAvg / ADC_RESOLUTION) * ADC_MAX_VOLTAGE;
}

void CurrentSensor::calibrateZeroCurrent(uint16_t samples) {
    Serial.println("[CurrentSensor] Calibrating zero-current offset... (Ensure motor is OFF)");
    _zeroOffsetV = readPinVoltageAverage(samples);
    Serial.printf("[CurrentSensor] Zero-current offset calibrated to: %.3f V\n", _zeroOffsetV);
}

float CurrentSensor::readCurrent() {
    float pinVoltage = readPinVoltageAverage(ADC_SAMPLE_COUNT);
    
    // Voltage difference from zero reference
    float voltageDiff = pinVoltage - _zeroOffsetV;

    // Convert voltage difference to current (Amps)
    float currentAmps = fabsf(voltageDiff) / _sensitivity;

    // Noise floor threshold filter (ignore noise below 0.05A / 50mA)
    if (currentAmps < 0.05f) {
        currentAmps = 0.0f;
    }

    return currentAmps;
}
