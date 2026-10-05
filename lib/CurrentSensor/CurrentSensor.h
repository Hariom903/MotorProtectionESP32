#ifndef CURRENT_SENSOR_H
#define CURRENT_SENSOR_H

#include <Arduino.h>
#include <Config.h>

class CurrentSensor {
public:
    explicit CurrentSensor(uint8_t pin = PIN_CURRENT_SENSOR,
                         float sensitivity = ACS712_SENSITIVITY,
                         float zeroOffsetV = ACS712_ZERO_OFFSET_V);

    void begin();
    float readCurrent();
    void calibrateZeroCurrent(uint16_t samples = 100);

    void setSensitivity(float sensitivity) { _sensitivity = sensitivity; }
    float getSensitivity() const { return _sensitivity; }
    float getZeroOffset() const { return _zeroOffsetV; }

private:
    uint8_t _pin;
    float _sensitivity;   // Volts per Amp
    float _zeroOffsetV;   // Pin voltage at 0 Amps

    float readPinVoltageAverage(uint16_t samples = ADC_SAMPLE_COUNT);
};

#endif // CURRENT_SENSOR_H
