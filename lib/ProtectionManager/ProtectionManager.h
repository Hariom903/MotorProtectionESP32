#ifndef PROTECTION_MANAGER_H
#define PROTECTION_MANAGER_H

#include <Arduino.h>
#include <Config.h>

class ProtectionManager {
public:
    ProtectionManager();

    void begin();

    // Evaluates current sensor data, updates state machine, and returns current system state
    SystemState evaluate(MotorState& state, bool isTempConnected);

    bool isCriticalFault(FaultType fault) const;
    bool hasStateChanged() const { return _stateChanged; }
    void clearStateChangedFlag() { _stateChanged = false; }

    FaultType getCurrentFault() const { return _currentFault; }
    SystemState getSystemState() const { return _currentState; }

private:
    SystemState _currentState;
    SystemState _previousState;
    FaultType _currentFault;
    FaultType _previousFault;
    bool _stateChanged;

    unsigned long _recoveryStartTime;
    bool _inRecoveryPhase;
};

#endif // PROTECTION_MANAGER_H
