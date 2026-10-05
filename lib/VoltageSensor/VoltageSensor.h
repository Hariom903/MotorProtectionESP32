#ifndef VOLTAGE_SENSOR_H
#define VOLTAGE_SENSOR_H

#include <Arduino.h>
#include <Config.h>

class VoltageSensor {
public:
    explicit VoltageSensor(uint8_t pin = PIN_VOLTAGE_SENSOR,
                          float dividerRatio = VOLTAGE_DIVIDER_RATIO,
                          float calibFactor = VOLTAGE_CALIB_FACTOR,
                          float calibOffset = VOLTAGE_CALIB_OFFSET);

    void begin();
    float readVoltage();
    void calibrate(float factor, float offset);

    float getCalibrationFactor() const { return _calibFactor; }
    float getCalibrationOffset() const { return _calibOffset; }

private:
    uint8_t _pin;
    float _dividerRatio;
    float _calibFactor;
    float _calibOffset;

    float readRawAdcAverage(uint16_t samples = ADC_SAMPLE_COUNT);
};

#endif // VOLTAGE_SENSOR_H
