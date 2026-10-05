#include "VoltageSensor.h"

VoltageSensor::VoltageSensor(uint8_t pin, float dividerRatio, float calibFactor, float calibOffset)
    : _pin(pin), _dividerRatio(dividerRatio), _calibFactor(calibFactor), _calibOffset(calibOffset) {}

void VoltageSensor::begin() {
    pinMode(_pin, INPUT);
    // ESP32 ADC attenuation setup for full range 0 - 3.3V
    analogSetPinAttenuation(_pin, ADC_11db);
    Serial.printf("[VoltageSensor] Initialized on GPIO %d (Divider Ratio: %.2f)\n", _pin, _dividerRatio);
}

float VoltageSensor::readRawAdcAverage(uint16_t samples) {
    uint32_t sum = 0;
    for (uint16_t i = 0; i < samples; i++) {
        sum += analogRead(_pin);
        delayMicroseconds(100);
    }
    return static_cast<float>(sum) / samples;
}

float VoltageSensor::readVoltage() {
    float rawAdcAvg = readRawAdcAverage(ADC_SAMPLE_COUNT);
    
    // ESP32 pin voltage (0 - 3.3V)
    float pinVoltage = (rawAdcAvg / ADC_RESOLUTION) * ADC_MAX_VOLTAGE;
    
    // Raw measured input voltage before divider calibration adjustments
    float measuredInputVoltage = pinVoltage * _dividerRatio;

    // Apply linear calibration formula: actual = measured * factor + offset
    float actualVoltage = (measuredInputVoltage * _calibFactor) + _calibOffset;

    // Noise floor filter (voltages below 0.2V are clamped to 0)
    if (actualVoltage < 0.2f) {
        actualVoltage = 0.0f;
    }

    return actualVoltage;
}

void VoltageSensor::calibrate(float factor, float offset) {
    _calibFactor = factor;
    _calibOffset = offset;
    Serial.printf("[VoltageSensor] Calibration updated: Factor=%.4f, Offset=%.4f\n", _calibFactor, _calibOffset);
}
