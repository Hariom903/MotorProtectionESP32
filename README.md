# ESP32 Smart Motor Protection & Fault Detection System

Production-grade, modular embedded C++ project for ESP32 designed using **PlatformIO** in VS Code with the **Arduino framework**.

> [!CAUTION]
> **SAFETY NOTICE & DISCLAIMER**  
> This project is designed **STRICTLY as a 12V DC MOTOR DEMONSTRATION PROTOTYPE**.  
> - **DO NOT** use this prototype directly with 230V AC mains voltage.  
> - **DO NOT** connect mains voltage directly to the ESP32 or breadboard.  
> - For real-world industrial or AC pump installations, consult qualified electrical personnel and use certified industrial isolation, contactors, thermal overload relays, fuses/MCBs, RCCBs, and IP-rated enclosures.

---

## 1. Project Overview

The **ESP32 Smart Motor Protection System** continuously monitors electrical and thermal parameters of a 12V DC motor:
1. **Voltage Monitoring** (0-25V DC Sensor)
2. **Current Monitoring** (ACS712 Current Sensor)
3. **Temperature Monitoring** (DS18B20 Waterproof Sensor)

### Core Protection Capabilities:
- **Under-Voltage Protection** (Trips when voltage drops below safe operating threshold)
- **Over-Voltage Protection** (Trips when voltage exceeds safe upper limit)
- **Over-Current Protection** (Trips when load current exceeds threshold)
- **Motor Startup Grace Period** (Suppresses false over-current trips during motor inrush current)
- **Over-Temperature Protection** (Trips when motor temperature exceeds max rating)
- **Sensor Failure Detection** (Trips on disconnected or faulty sensors)
- **Fault Recovery Delay** (Requires safe readings for a configurable period before clearing fault)
- **Autonomous Local Protection** (Motor protection logic operates locally even if Wi-Fi/Internet is disconnected)
- **Laravel Backend Integration** (Telemetry and fault notifications via REST API)
- **Interactive TEST MODE** (Simulate faults via Serial without hardware stress)

---

## 2. Hardware List & Components

| Component | Description | Quantity |
| :--- | :--- | :--- |
| **ESP32 Dev Module** | Microcontroller board with Wi-Fi & Bluetooth | 1 |
| **12V DC Motor** | Prototype 12V DC motor / load | 1 |
| **12V DC Power Supply** | Main power source for motor | 1 |
| **Buck Converter (12V to 5V)** | Powers ACS712 sensor and relay coil | 1 |
| **Relay Module** | 5V relay module with optocoupler isolation | 1 |
| **ACS712 Current Sensor** | 5A / 20A / 30A DC Hall-effect current module | 1 |
| **0-25V DC Voltage Sensor** | Resistor divider sensor module (5:1 ratio) | 1 |
| **DS18B20 Sensor** | Waterproof digital temperature sensor | 1 |
| **Status LEDs** | Green (Normal), Yellow (Warning), Red (Fault) | 3 |
| **Piezo Buzzer** | Audio alarm for critical faults | 1 |
| **Resistors** | 4.7kΩ pull-up for DS18B20, 220Ω for LEDs | 4 |
| **Jumper Wires & Breadboard**| Wiring interconnects | Assorted |

---

## 3. Pin Mapping & Hardware Connections

### ESP32 GPIO Connections:

| Component | ESP32 Pin | Signal Type | Description |
| :--- | :--- | :--- | :--- |
| **DS18B20 Data** | `GPIO 4` | Digital Input/Output | OneWire Data (Requires 4.7kΩ pull-up to 3.3V) |
| **Voltage Sensor OUT** | `GPIO 34` | ADC Input (`ADC1_CH6`) | Analog voltage divider output |
| **ACS712 OUT** | `GPIO 35` | ADC Input (`ADC1_CH7`) | Analog current sensor output |
| **Relay IN** | `GPIO 23` | Digital Output | Controls motor power relay |
| **Green LED** | `GPIO 16` | Digital Output | Normal Operation Indicator |
| **Yellow LED** | `GPIO 17` | Digital Output | Warning Indicator |
| **Red LED** | `GPIO 18` | Digital Output | Fault/Critical Indicator |
| **Buzzer** | `GPIO 19` | Digital Output | Audio Alarm Output |

---

## 4. 12V DC Prototype Wiring Diagram

```
                       +-------------------+
                       | 12V DC Power Supply|
                       +---------+---------+
                                 |
                        +--------+--------+
                        |                 |
                  +-----v-----+     +-----v-----+
                  | Buck Conv |     | 12V Motor |
                  | 12V -> 5V |     +-----+-----+
                  +-----+-----+           |
                        |            +----v----+
                        |            | ACS712  |
                        |            +----+----+
                        |                 |
                        |            +----v----+
                        |            | Relay   | (NO / COM)
                        |            +----+----+
                        |                 |
                        |            +----v----+
                        |            | GND 12V |
                        |            +---------+
                        |
            +-----------v-----------+
            |      ESP32 Board      |
            |                       |
            | 5V -> Vin    GND->GND |
            | GPIO 4  <-- DS18B20   | (with 4.7k pull-up to 3.3V)
            | GPIO 34 <-- Voltage   | (Connected across Motor 12V input)
            | GPIO 35 <-- ACS712    |
            | GPIO 23 --> Relay IN  |
            | GPIO 16 --> Green LED |
            | GPIO 17 --> Yellow LED|
            | GPIO 18 --> Red LED   |
            | GPIO 19 --> Buzzer    |
            +-----------------------+
```

---

## 5. Software Architecture & Directory Structure

```
MotorProtectionESP32/
├── platformio.ini              # PlatformIO environment configuration
├── include/
│   └── Config.h                 # Central configuration, pins, thresholds, & state models
├── src/
│   └── main.cpp                 # Main loop execution & non-blocking scheduler
├── lib/
│   ├── TemperatureSensor/       # DS18B20 OneWire sensor driver
│   ├── VoltageSensor/           # 0-25V ADC voltage sensor driver
│   ├── CurrentSensor/           # ACS712 Hall-effect current sensor driver
│   ├── MotorController/         # Optocoupled Relay / Motor driver controller
│   ├── ProtectionManager/       # Fault state machine & protection logic
│   ├── IndicatorManager/        # Non-blocking LED & Buzzer status driver
│   ├── WiFiManager/             # Non-blocking auto-reconnecting Wi-Fi driver
│   └── ApiClient/               # HTTP JSON Client for Laravel backend API
└── README.md                    # System documentation
```

---

## 6. Software Setup & PlatformIO Compilation

1. Open **VS Code** with the **PlatformIO IDE** extension installed.
2. Open the project folder `MotorProtectionESP32`.
3. Open `include/Config.h` and update your Wi-Fi credentials and Laravel API URL:
   ```cpp
   #define WIFI_SSID     "Your_WiFi_SSID"
   #define WIFI_PASSWORD "Your_WiFi_Password"
   #define API_BASE_URL  "http://192.168.1.100:8000"
   #define API_TOKEN     "your_bearer_token"
   ```
4. Build the project using PlatformIO CLI or VS Code GUI:
   ```bash
   pio run
   ```
5. Flash firmware to ESP32:
   ```bash
   pio run --target upload
   ```
6. Open Serial Monitor (115200 baud):
   ```bash
   pio device monitor -b 115200
   ```

---

## 7. Calibration Guide

### A. Voltage Sensor Calibration
1. Measure true supply voltage across motor terminals using a multimeter (e.g., `12.15V`).
2. Read voltage output on Serial Monitor (e.g., `11.80V`).
3. Calculate calibration factor:
   $$\text{Factor} = \frac{\text{Multimeter Reading}}{\text{ESP32 Reading}} = \frac{12.15}{11.80} = 1.0296$$
4. Update `VOLTAGE_CALIB_FACTOR` in `Config.h`.

### B. ACS712 Current Sensor Calibration
1. Ensure motor is **OFF** ($0\text{ A}$).
2. Send command `c` or `C` in Serial Monitor to execute zero-current auto calibration (`calibrateZeroCurrent()`).
3. Set correct sensor model sensitivity in `Config.h`:
   - **ACS712 5A Model**: `0.185` V/A
   - **ACS712 20A Model**: `0.100` V/A
   - **ACS712 30A Model**: `0.066` V/A

### C. Temperature Sensor Calibration
1. Place DS18B20 sensor alongside a reference thermometer.
2. Verify reading accuracy.

---

## 8. Interactive TEST MODE (Safe Fault Demonstration)

To test protection logic without physically overloading hardware:

1. Open Serial Monitor at **115200 baud**.
2. Press key **`t`** to toggle TEST MODE.
3. Use key shortcuts to inject simulated states:
   - **`1`** : Inject **Under-Voltage** ($9.0\text{ V}$) $\rightarrow$ Motor turns OFF, Red LED + Buzzer ON
   - **`2`** : Inject **Over-Voltage** ($15.5\text{ V}$) $\rightarrow$ Motor turns OFF, Red LED + Buzzer ON
   - **`3`** : Inject **Over-Current** ($4.2\text{ A}$) $\rightarrow$ Motor turns OFF, Red LED + Buzzer ON
   - **`4`** : Inject **Over-Temperature** ($68.0^\circ\text{C}$) $\rightarrow$ Motor turns OFF, Red LED + Buzzer ON
   - **`0`** : Reset to Normal simulated values ($12.0\text{V}$, $1.5\text{A}$, $35.0^\circ\text{C}$)
   - **`o`** : Turn Motor ON
   - **`f`** : Turn Motor OFF
   - **`h`** : Show Help Menu

---

## 9. Laravel Backend Requirements

The system sends telemetry and heartbeat signals to your Laravel REST API.

### Endpoint 1: Send Readout / Fault Event
`POST /api/iot/readings`

#### Request JSON (Normal):
```json
{
  "device_uid": "ESP32-MOTOR-001",
  "motor_id": 1,
  "voltage": 11.82,
  "current": 1.32,
  "temperature": 43.6,
  "motor_status": "ON",
  "fault": null
}
```

#### Request JSON (Fault Event):
```json
{
  "device_uid": "ESP32-MOTOR-001",
  "motor_id": 1,
  "voltage": 13.50,
  "current": 4.20,
  "temperature": 52.4,
  "motor_status": "OFF",
  "fault": "OVER_CURRENT"
}
```

### Endpoint 2: Periodic Heartbeat
`POST /api/iot/heartbeat`

#### Request JSON:
```json
{
  "device_uid": "ESP32-MOTOR-001",
  "status": "ONLINE"
}
```

---

## 10. Hardware Testing Sequence

Follow this step-by-step verification checklist:

- [x] **TEST 1: ESP32 Boot** - Verify Serial banner prints correctly at 115200 baud.
- [x] **TEST 2: Temp Sensor** - Ensure DS18B20 returns valid temperature.
- [x] **TEST 3: Voltage Reading** - Confirm voltage reading matches DC supply.
- [x] **TEST 4: Current Reading** - Confirm 0.00A reading with motor idle.
- [x] **TEST 5: Motor ON/OFF** - Command `o` and `f` to test relay actuation.
- [x] **TEST 6: Under-Voltage** - Send `1` to test under-voltage motor shutdown.
- [x] **TEST 7: Over-Voltage** - Send `2` to test over-voltage shutdown.
- [x] **TEST 8: Over-Current** - Send `3` to test over-current trip.
- [x] **TEST 9: Over-Temp** - Send `4` to test thermal protection cut-off.
- [x] **TEST 10: Wi-Fi Disconnect** - Disconnect Wi-Fi router; confirm protection continues locally.
- [x] **TEST 11: Laravel API** - Verify HTTP 200/201 response logging on server.
- [x] **TEST 12: Fault Recovery** - Restore values to normal (`0`); verify 5s recovery delay before state returns to `NORMAL`.
