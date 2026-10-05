#ifndef INDICATOR_MANAGER_H
#define INDICATOR_MANAGER_H

#include <Arduino.h>
#include <Config.h>

class IndicatorManager {
public:
    explicit IndicatorManager(uint8_t greenPin = PIN_LED_GREEN,
                             uint8_t yellowPin = PIN_LED_YELLOW,
                             uint8_t redPin = PIN_LED_RED,
                             uint8_t buzzerPin = PIN_BUZZER);

    void begin();
    void showNormal();
    void showWarning();
    void showFault();
    void showRecovered();
    void turnOffAll();

    // Non-blocking update loop call
    void update(SystemState state);

private:
    uint8_t _greenPin;
    uint8_t _yellowPin;
    uint8_t _redPin;
    uint8_t _buzzerPin;

    unsigned long _lastBlinkTime;
    bool _blinkState;
};

#endif // INDICATOR_MANAGER_H
