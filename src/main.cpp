#include <Arduino.h>
#include "Config.h"
#include "TemperatureSensor.h"
#include "VoltageSensor.h"
#include "CurrentSensor.h"
#include "MotorController.h"
#include "ProtectionManager.h"
#include "IndicatorManager.h"
#include "WiFiManager.h"
#include "ApiClient.h"

// Instantiate Core Modules
TemperatureSensor tempSensor(PIN_DS18B20);
VoltageSensor     voltageSensor(PIN_VOLTAGE_SENSOR);
CurrentSensor     currentSensor(PIN_CURRENT_SENSOR);
MotorController   motorController(PIN_RELAY, RELAY_ACTIVE_HIGH);
ProtectionManager protectionManager;
IndicatorManager  indicatorManager(PIN_LED_GREEN, PIN_LED_YELLOW, PIN_LED_RED, PIN_BUZZER);
WiFiManager       wifiManager(WIFI_SSID, WIFI_PASSWORD);
ApiClient         apiClient(API_BASE_URL, API_TOKEN, DEVICE_UID, MOTOR_ID);

// Global State Tracker
MotorState currentState;
bool activeTestMode = TEST_MODE;
float testVoltage = TEST_VOLTAGE;
float testCurrent = TEST_CURRENT;
float testTemp = TEST_TEMPERATURE;

// Non-blocking Timers
unsigned long lastSensorSampleMs = 0;
unsigned long lastApiSendMs       = 0;
unsigned long lastHeartbeatMs     = 0;
unsigned long lastSerialPrintMs   = 0;

// Function Declarations
void processSerialCommands();
void printStatusBanner();

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("\n==================================================");
    Serial.println("  ESP32 Smart Motor Protection System Starting... ");
    Serial.println("==================================================");

    // Initialize Subsystems
    indicatorManager.begin();
    indicatorManager.turnOffAll();

    motorController.begin();
    voltageSensor.begin();
    currentSensor.begin();
    tempSensor.begin();

    protectionManager.begin();
    wifiManager.begin();
    apiClient.begin();

    // Zero-calibrate current sensor at startup (assumes motor starts OFF)
    currentSensor.calibrateZeroCurrent();

    // Default State Initialization
    currentState.voltage = 0.0f;
    currentState.current = 0.0f;
    currentState.temperature = 25.0f;
    currentState.motorRunning = false;
    currentState.faultType = FaultType::NO_FAULT;
    currentState.faultSeverity = FaultSeverity::SEVERITY_NONE;
    currentState.systemState = SystemState::NORMAL;
    currentState.timestamp = millis();

    // Optionally turn motor ON on boot for testing (if safe)
    Serial.println("[System] Initial setup complete. Type 'h' in Serial for interactive test commands.");
    motorController.turnOn();
}

void loop() {
    unsigned long currentMs = millis();

    // ------------------------------------------------------------------------
    // 1. Maintain Wi-Fi Connection (Non-blocking)
    // ------------------------------------------------------------------------
    wifiManager.update();

    // ------------------------------------------------------------------------
    // 2. Read Sensors (Interval Driven)
    // ------------------------------------------------------------------------
    if (currentMs - lastSensorSampleMs >= SENSOR_SAMPLE_INTERVAL_MS) {
        lastSensorSampleMs = currentMs;

        currentState.motorRunning = motorController.isRunning();
        if (currentState.motorRunning) {
            currentState.timestamp = motorController.getMotorStartTime();
        }

        if (activeTestMode) {
            // Simulated sensor readings during TEST_MODE
            currentState.voltage = testVoltage;
            currentState.current = testCurrent;
            currentState.temperature = testTemp;
        } else {
            // Real Hardware Readings
            currentState.voltage = voltageSensor.readVoltage();
            currentState.current = currentSensor.readCurrent();
            currentState.temperature = tempSensor.readTemperature();
        }

        // --------------------------------------------------------------------
        // 3. Protection Logic & Emergency Cut-off
        // --------------------------------------------------------------------
        bool tempConnected = activeTestMode ? true : tempSensor.isConnected();
        SystemState state = protectionManager.evaluate(currentState, tempConnected);

        // Immediate Action: Turn Motor OFF if critical fault occurs
        if (protectionManager.isCriticalFault(currentState.faultType)) {
            if (motorController.isRunning()) {
                Serial.printf("[CRITICAL SAFETY INTERVENTION] Fault Detected [%s]! Emergency Motor OFF.\n",
                              faultTypeToString(currentState.faultType));
                motorController.turnOff();
                currentState.motorRunning = false;
            }
        }

        // --------------------------------------------------------------------
        // 4. Immediate Telemetry Update on Fault State Transition
        // --------------------------------------------------------------------
        if (protectionManager.hasStateChanged()) {
            Serial.println("[Telemetry] Instant fault state change detected. Dispatching immediate API alert...");
            apiClient.sendReadings(currentState);
            protectionManager.clearStateChangedFlag();
        }
    }

    // ------------------------------------------------------------------------
    // 5. Update Status LEDs & Buzzer Indicators
    // ------------------------------------------------------------------------
    indicatorManager.update(currentState.systemState);

    // ------------------------------------------------------------------------
    // 6. Periodic API Telemetry Upload
    // ------------------------------------------------------------------------
    if (currentMs - lastApiSendMs >= API_SEND_INTERVAL_MS) {
        lastApiSendMs = currentMs;
        apiClient.sendReadings(currentState);
    }

    // ------------------------------------------------------------------------
    // 7. Periodic API Heartbeat Ping
    // ------------------------------------------------------------------------
    if (currentMs - lastHeartbeatMs >= HEARTBEAT_INTERVAL_MS) {
        lastHeartbeatMs = currentMs;
        apiClient.sendHeartbeat("ONLINE");
    }

    // ------------------------------------------------------------------------
    // 8. Serial Monitor Debug Output
    // ------------------------------------------------------------------------
    if (currentMs - lastSerialPrintMs >= 2000) {
        lastSerialPrintMs = currentMs;
        printStatusBanner();
    }

    // ------------------------------------------------------------------------
    // 9. Process User Serial Commands
    // ------------------------------------------------------------------------
    processSerialCommands();
}

void printStatusBanner() {
    Serial.println("\n================================");
    Serial.println("Motor Protection System");
    Serial.println("================================");
    Serial.printf("Voltage:     %.2f V %s\n", currentState.voltage, activeTestMode ? "(SIM)" : "");
    Serial.printf("Current:     %.2f A %s\n", currentState.current, activeTestMode ? "(SIM)" : "");
    Serial.printf("Temperature: %.1f C %s\n", currentState.temperature, activeTestMode ? "(SIM)" : "");
    Serial.printf("Motor:       %s\n", currentState.motorRunning ? "ON" : "OFF");
    Serial.printf("Fault:       %s\n", faultTypeToString(currentState.faultType));
    Serial.printf("State:       %s\n", systemStateToString(currentState.systemState));
    Serial.printf("WiFi:        %s (IP: %s)\n", wifiManager.isConnected() ? "CONNECTED" : "DISCONNECTED", wifiManager.getLocalIP().c_str());
    Serial.printf("API:         %s\n", apiClient.getLastApiStatus().c_str());
    Serial.println("================================\n");
}

void processSerialCommands() {
    if (Serial.available() > 0) {
        char cmd = Serial.read();

        switch (cmd) {
            case 't':
            case 'T':
                activeTestMode = !activeTestMode;
                Serial.printf("\n[TEST MODE] Switched to: %s\n", activeTestMode ? "ENABLED (Simulated Values)" : "DISABLED (Real Sensors)");
                break;

            case '1': // Inject Under Voltage
                activeTestMode = true;
                testVoltage = 9.0f;
                testCurrent = 1.5f;
                testTemp = 35.0f;
                Serial.println("\n[TEST INJECTION] Injected Under-Voltage (9.0 V)");
                break;

            case '2': // Inject Over Voltage
                activeTestMode = true;
                testVoltage = 15.5f;
                testCurrent = 1.5f;
                testTemp = 35.0f;
                Serial.println("\n[TEST INJECTION] Injected Over-Voltage (15.5 V)");
                break;

            case '3': // Inject Over Current
                activeTestMode = true;
                testVoltage = 12.0f;
                testCurrent = 4.2f;
                testTemp = 35.0f;
                Serial.println("\n[TEST INJECTION] Injected Over-Current (4.2 A)");
                break;

            case '4': // Inject Over Temperature
                activeTestMode = true;
                testVoltage = 12.0f;
                testCurrent = 1.5f;
                testTemp = 68.0f;
                Serial.println("\n[TEST INJECTION] Injected Over-Temperature (68.0 C)");
                break;

            case '0': // Normal Injection
                activeTestMode = true;
                testVoltage = 12.0f;
                testCurrent = 1.5f;
                testTemp = 35.0f;
                Serial.println("\n[TEST INJECTION] Reset to Normal Simulated Values (12.0V, 1.5A, 35.0C)");
                break;

            case 'o':
            case 'O':
                if (protectionManager.isCriticalFault(currentState.faultType)) {
                    Serial.println("\n[Manual Control] CANNOT turn motor ON while CRITICAL FAULT exists! Reset fault values first.");
                } else {
                    motorController.turnOn();
                }
                break;

            case 'f':
            case 'F':
                motorController.turnOff();
                break;

            case 'c':
            case 'C':
                if (!motorController.isRunning()) {
                    currentSensor.calibrateZeroCurrent();
                } else {
                    Serial.println("\n[Calibration] Turn motor OFF before zero-calibrating current sensor!");
                }
                break;

            case 'h':
            case 'H':
                Serial.println("\n--- Interactive Serial Commands ---");
                Serial.println("  t/T : Toggle TEST_MODE (Simulated / Real)");
                Serial.println("  1   : Inject Under-Voltage Fault (9.0V)");
                Serial.println("  2   : Inject Over-Voltage Fault (15.5V)");
                Serial.println("  3   : Inject Over-Current Fault (4.2A)");
                Serial.println("  4   : Inject Over-Temperature Fault (68.0C)");
                Serial.println("  0   : Reset Simulated Values to Normal");
                Serial.println("  o/O : Turn Motor ON");
                Serial.println("  f/F : Turn Motor OFF");
                Serial.println("  c/C : Calibrate ACS712 Zero Current");
                Serial.println("------------------------------------");
                break;
        }
    }
}
