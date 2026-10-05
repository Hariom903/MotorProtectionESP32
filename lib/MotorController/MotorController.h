#ifndef MOTOR_CONTROLLER_H
#define MOTOR_CONTROLLER_H

#include <Arduino.h>
#include <Config.h>

class MotorController {
public:
    explicit MotorController(uint8_t relayPin = PIN_RELAY, bool activeHigh = RELAY_ACTIVE_HIGH);

    void begin();
    void turnOn();
    void turnOff();
    bool isRunning() const;
    unsigned long getMotorStartTime() const;

private:
    uint8_t _relayPin;
    bool _activeHigh;
    bool _running;
    unsigned long _motorStartTime;
};

#endif // MOTOR_CONTROLLER_H
