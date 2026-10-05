#include "ProtectionManager.h"

ProtectionManager::ProtectionManager()
    : _currentState(SystemState::NORMAL),
      _previousState(SystemState::NORMAL),
      _currentFault(FaultType::NO_FAULT),
      _previousFault(FaultType::NO_FAULT),
      _stateChanged(false),
      _recoveryStartTime(0),
      _inRecoveryPhase(false) {}

void ProtectionManager::begin() {
    _currentState = SystemState::NORMAL;
    _previousState = SystemState::NORMAL;
    _currentFault = FaultType::NO_FAULT;
    _previousFault = FaultType::NO_FAULT;
    _stateChanged = false;
    _inRecoveryPhase = false;
    Serial.println("[ProtectionManager] Protection system initialized.");
}

bool ProtectionManager::isCriticalFault(FaultType fault) const {
    return fault != FaultType::NO_FAULT;
}

SystemState ProtectionManager::evaluate(MotorState& state, bool isTempConnected) {
    FaultType detectedFault = FaultType::NO_FAULT;
    FaultSeverity severity = FaultSeverity::SEVERITY_NONE;
    SystemState nextState = SystemState::NORMAL;

    // 1. Critical Sensor Verification
    if (!isTempConnected || state.temperature <= -100.0f) {
        detectedFault = FaultType::SENSOR_ERROR;
        severity = FaultSeverity::SEVERITY_CRITICAL;
    }
    // 2. Over-Temperature Protection
    else if (state.temperature > TEMP_MAX) {
        detectedFault = FaultType::OVER_TEMPERATURE;
        severity = FaultSeverity::SEVERITY_CRITICAL;
    }
    // 3. Voltage Threshold Protections
    else if (state.voltage < VOLTAGE_MIN && state.voltage > 0.5f) { // Ignore 0V when power off
        detectedFault = FaultType::UNDER_VOLTAGE;
        severity = FaultSeverity::SEVERITY_CRITICAL;
    }
    else if (state.voltage > VOLTAGE_MAX) {
        detectedFault = FaultType::OVER_VOLTAGE;
        severity = FaultSeverity::SEVERITY_CRITICAL;
    }
    // 4. Over-Current Protection with Startup Grace Period
    else if (state.motorRunning) {
        unsigned long runningDuration = millis() - state.timestamp;
        if (runningDuration > STARTUP_GRACE_PERIOD_MS) {
            if (state.current > CURRENT_MAX) {
                detectedFault = FaultType::OVER_CURRENT;
                severity = FaultSeverity::SEVERITY_CRITICAL;
            }
        } else {
            // During startup grace period, log potential inrush current
            if (state.current > CURRENT_MAX) {
                Serial.printf("[ProtectionManager] Inrush current startup spike suppressed: %.2f A (Grace period active)\n", state.current);
            }
        }
    }

    // 5. Evaluate Warning State (if no critical fault exists)
    if (severity == FaultSeverity::SEVERITY_NONE) {
        if (state.current > (CURRENT_MAX * WARNING_CURRENT_RATIO) ||
            state.temperature > (TEMP_MAX * WARNING_TEMP_RATIO)) {
            severity = FaultSeverity::SEVERITY_WARNING;
            nextState = SystemState::WARNING;
        } else {
            nextState = SystemState::NORMAL;
        }
    } else {
        nextState = SystemState::CRITICAL;
    }

    // 6. Handle Fault Recovery State Machine
    if (_currentState == SystemState::CRITICAL) {
        if (nextState != SystemState::CRITICAL) {
            // Sensor readings have returned to safe range
            if (!_inRecoveryPhase) {
                _inRecoveryPhase = true;
                _recoveryStartTime = millis();
                Serial.println("[ProtectionManager] Readings returned to safe range. Recovery timer started...");
            } else {
                if (millis() - _recoveryStartTime >= FAULT_RECOVERY_DELAY_MS) {
                    _inRecoveryPhase = false;
                    nextState = SystemState::RECOVERED;
                    detectedFault = FaultType::NO_FAULT;
                    severity = FaultSeverity::SEVERITY_NONE;
                    Serial.println("[ProtectionManager] System successfully RECOVERED from fault state.");
                } else {
                    // Hold in CRITICAL until recovery timer completes
                    nextState = SystemState::CRITICAL;
                }
            }
        } else {
            // Reset recovery phase if fault re-occurs
            _inRecoveryPhase = false;
        }
    } else if (_currentState == SystemState::RECOVERED) {
        // Transition smooth from RECOVERED to NORMAL
        nextState = SystemState::NORMAL;
        detectedFault = FaultType::NO_FAULT;
        severity = FaultSeverity::SEVERITY_NONE;
    }

    // 7. Track State Transitions to avoid spamming alerts
    _currentFault = detectedFault;
    if (nextState != _currentState || detectedFault != _previousFault) {
        _stateChanged = true;
        Serial.printf("[ProtectionManager] STATE CHANGE: [%s] -> [%s] | Fault: [%s]\n",
                      systemStateToString(_currentState),
                      systemStateToString(nextState),
                      faultTypeToString(detectedFault));
        _previousState = _currentState;
        _previousFault = _currentFault;
        _currentState = nextState;
    } else {
        _stateChanged = false;
    }

    // Update state structure for callers
    state.faultType = _currentFault;
    state.faultSeverity = severity;
    state.systemState = _currentState;

    return _currentState;
}
