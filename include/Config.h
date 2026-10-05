#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ============================================================================
// WI-FI & API CONFIGURATION
// ============================================================================
#define WIFI_SSID             "IGNIS_5G"
#define WIFI_PASSWORD         "Ignis2025"

#define API_BASE_URL          "http://192.168.1.100:8000"
#define API_READINGS_ENDPOINT "/api/iot/readings"
#define API_HEARTBEAT_ENDPOINT "/api/iot/heartbeat"
#define API_TOKEN             "your_laravel_bearer_token_here"

#define DEVICE_UID            "ESP32-MOTOR-001"
#define MOTOR_ID              1
#define API_TIMEOUT_MS        3000

// ============================================================================
// HARDWARE PIN MAPPING
// ============================================================================
#define PIN_DS18B20           4   // OneWire DS18B20 Temp Sensor Data
#define PIN_VOLTAGE_SENSOR    34  // 0-25V DC Voltage Sensor (ADC1_CH6)
#define PIN_CURRENT_SENSOR    35  // ACS712 Current Sensor (ADC1_CH7)
#define PIN_RELAY             23  // Relay Module / Motor Driver IN
#define PIN_LED_GREEN         16  // Green Status LED (Normal)
#define PIN_LED_YELLOW        17  // Yellow Status LED (Warning)
#define PIN_LED_RED           18  // Red Status LED (Fault)
#define PIN_BUZZER            19  // Alarm Buzzer

// ============================================================================
// MOTOR RATED SPECIFICATIONS & PROTECTION LIMITS
// ============================================================================
#define MOTOR_RATED_VOLTAGE   12.0f // Volts DC
#define MOTOR_RATED_CURRENT   2.0f  // Amps DC

#define VOLTAGE_MIN           10.0f // Under-voltage trip threshold (V)
#define VOLTAGE_MAX           14.5f // Over-voltage trip threshold (V)
#define CURRENT_MAX           3.5f  // Over-current trip threshold (A)
#define TEMP_MAX              60.0f // Over-temperature trip threshold (°C)

// Warning thresholds (Percentage of max threshold)
#define WARNING_CURRENT_RATIO 0.85f // 85% of max current triggers warning
#define WARNING_TEMP_RATIO    0.85f // 85% of max temp triggers warning

// ============================================================================
// SENSOR CALIBRATION PARAMETERS
// ============================================================================
// Voltage Sensor (0-25V DC divider: typically 30k / 7.5k ratio = 5:1)
#define VOLTAGE_DIVIDER_RATIO 5.0f
#define VOLTAGE_CALIB_FACTOR  1.0f
#define VOLTAGE_CALIB_OFFSET  0.0f

// ACS712 Current Sensor
// Sensitivity: 0.185 V/A (5A model), 0.100 V/A (20A model), 0.066 V/A (30A model)
#define ACS712_SENSITIVITY    0.185f
#define ACS712_VCC            5.0f  // Sensor VCC power
#define ACS712_ZERO_OFFSET_V  2.5f  // Zero current voltage (VCC / 2)

// ESP32 ADC Hardware Specs
#define ADC_MAX_VOLTAGE       3.3f
#define ADC_RESOLUTION        4095.0f
#define ADC_SAMPLE_COUNT      50    // Number of samples for averaging

// ============================================================================
// MOTOR RELAY CONFIGURATION
// ============================================================================
#define RELAY_ACTIVE_HIGH     true  // true: HIGH turns motor ON, false: LOW turns motor ON

// ============================================================================
// SYSTEM TIMERS & INTERVALS (in milliseconds)
// ============================================================================
#define STARTUP_GRACE_PERIOD_MS   2500  // Ignore startup current spike for 2.5s
#define FAULT_RECOVERY_DELAY_MS   5000  // Safe readings required for 5s to recover
#define SENSOR_SAMPLE_INTERVAL_MS 200   // Sensor sampling rate
#define API_SEND_INTERVAL_MS      5000  // Telemetry upload rate
#define HEARTBEAT_INTERVAL_MS     15000 // Heartbeat ping rate
#define WIFI_RECONNECT_INTERVAL_MS 10000// Wi-Fi check interval

// ============================================================================
// SIMULATION / TEST MODE
// ============================================================================
// Set TEST_MODE to true for safe fault demonstration without hardware stresses
#define TEST_MODE             false
#define TEST_VOLTAGE          12.0f
#define TEST_CURRENT          1.5f
#define TEST_TEMPERATURE      35.0f

// ============================================================================
// DATA ENUMS AND STRUCTURES
// ============================================================================
enum class FaultType {
    NO_FAULT,
    UNDER_VOLTAGE,
    OVER_VOLTAGE,
    OVER_CURRENT,
    OVER_TEMPERATURE,
    SENSOR_ERROR
};

enum class FaultSeverity {
    SEVERITY_NONE,
    SEVERITY_WARNING,
    SEVERITY_CRITICAL
};

enum class SystemState {
    NORMAL,
    WARNING,
    CRITICAL,
    RECOVERED
};

struct MotorState {
    float voltage;
    float current;
    float temperature;
    bool motorRunning;
    FaultType faultType;
    FaultSeverity faultSeverity;
    SystemState systemState;
    unsigned long timestamp;
};

// Helper utilities for string conversions
inline const char* faultTypeToString(FaultType fault) {
    switch (fault) {
        case FaultType::NO_FAULT:         return "NONE";
        case FaultType::UNDER_VOLTAGE:    return "UNDER_VOLTAGE";
        case FaultType::OVER_VOLTAGE:     return "OVER_VOLTAGE";
        case FaultType::OVER_CURRENT:     return "OVER_CURRENT";
        case FaultType::OVER_TEMPERATURE: return "OVER_TEMPERATURE";
        case FaultType::SENSOR_ERROR:     return "SENSOR_ERROR";
        default:                          return "UNKNOWN_FAULT";
    }
}

inline const char* systemStateToString(SystemState state) {
    switch (state) {
        case SystemState::NORMAL:    return "NORMAL";
        case SystemState::WARNING:   return "WARNING";
        case SystemState::CRITICAL:  return "CRITICAL";
        case SystemState::RECOVERED: return "RECOVERED";
        default:                     return "UNKNOWN_STATE";
    }
}

#endif // CONFIG_H
