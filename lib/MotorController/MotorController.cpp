#include "MotorController.h"

MotorController::MotorController(uint8_t relayPin, bool activeHigh)
    : _relayPin(relayPin), _activeHigh(activeHigh), _running(false), _motorStartTime(0) {}

void MotorController::begin() {
    pinMode(_relayPin, OUTPUT);
    turnOff(); // Ensure motor starts in OFF state
    Serial.printf("[MotorController] Initialized Relay on GPIO %d (Active %s)\n",
                  _relayPin, _activeHigh ? "HIGH" : "LOW");
}

void MotorController::turnOn() {
    if (!_running) {
        digitalWrite(_relayPin, _activeHigh ? HIGH : LOW);
        _running = true;
        _motorStartTime = millis();
        Serial.println("[MotorController] Motor turned ON.");
    }
}

void MotorController::turnOff() {
    digitalWrite(_relayPin, _activeHigh ? LOW : HIGH);
    if (_running) {
        Serial.println("[MotorController] Motor turned OFF.");
    }
    _running = false;
}

bool MotorController::isRunning() const {
    return _running;
}

unsigned long MotorController::getMotorStartTime() const {
    return _motorStartTime;
}
