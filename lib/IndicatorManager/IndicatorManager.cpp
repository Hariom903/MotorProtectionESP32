#include "IndicatorManager.h"

IndicatorManager::IndicatorManager(uint8_t greenPin, uint8_t yellowPin, uint8_t redPin, uint8_t buzzerPin)
    : _greenPin(greenPin), _yellowPin(yellowPin), _redPin(redPin), _buzzerPin(buzzerPin),
      _lastBlinkTime(0), _blinkState(false) {}

void IndicatorManager::begin() {
    pinMode(_greenPin, OUTPUT);
    pinMode(_yellowPin, OUTPUT);
    pinMode(_redPin, OUTPUT);
    pinMode(_buzzerPin, OUTPUT);

    turnOffAll();
    Serial.println("[IndicatorManager] LEDs and Buzzer initialized.");
}

void IndicatorManager::turnOffAll() {
    digitalWrite(_greenPin, LOW);
    digitalWrite(_yellowPin, LOW);
    digitalWrite(_redPin, LOW);
    digitalWrite(_buzzerPin, LOW);
}

void IndicatorManager::showNormal() {
    digitalWrite(_greenPin, HIGH);
    digitalWrite(_yellowPin, LOW);
    digitalWrite(_redPin, LOW);
    digitalWrite(_buzzerPin, LOW);
}

void IndicatorManager::showWarning() {
    digitalWrite(_greenPin, LOW);
    digitalWrite(_yellowPin, HIGH);
    digitalWrite(_redPin, LOW);
    digitalWrite(_buzzerPin, LOW);
}

void IndicatorManager::showFault() {
    digitalWrite(_greenPin, LOW);
    digitalWrite(_yellowPin, LOW);
    digitalWrite(_redPin, HIGH);
    digitalWrite(_buzzerPin, HIGH);
}

void IndicatorManager::showRecovered() {
    // Both Green and Yellow lit briefly during recovered state
    digitalWrite(_greenPin, HIGH);
    digitalWrite(_yellowPin, HIGH);
    digitalWrite(_redPin, LOW);
    digitalWrite(_buzzerPin, LOW);
}

void IndicatorManager::update(SystemState state) {
    unsigned long currentMs = millis();

    switch (state) {
        case SystemState::NORMAL:
            showNormal();
            break;

        case SystemState::WARNING:
            // Non-blocking yellow LED pulse / slow blink every 500ms
            if (currentMs - _lastBlinkTime >= 500) {
                _lastBlinkTime = currentMs;
                _blinkState = !_blinkState;
            }
            digitalWrite(_greenPin, LOW);
            digitalWrite(_yellowPin, _blinkState ? HIGH : LOW);
            digitalWrite(_redPin, LOW);
            digitalWrite(_buzzerPin, LOW);
            break;

        case SystemState::CRITICAL:
            // Fast red blink and alarm beep every 200ms
            if (currentMs - _lastBlinkTime >= 200) {
                _lastBlinkTime = currentMs;
                _blinkState = !_blinkState;
            }
            digitalWrite(_greenPin, LOW);
            digitalWrite(_yellowPin, LOW);
            digitalWrite(_redPin, HIGH); // Solid RED
            digitalWrite(_buzzerPin, _blinkState ? HIGH : LOW); // Beeping alarm
            break;

        case SystemState::RECOVERED:
            showRecovered();
            break;
    }
}
