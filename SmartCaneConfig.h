
#ifndef SMART_CANE_CONFIG_H
#define SMART_CANE_CONFIG_H

#include <Arduino.h>

namespace SmartCane {

// ============================================================
// 1. PIN CONFIGURATION
// ============================================================

// HC-SR04 Ultrasonic Sensor
const byte TRIG_PIN = 7;
const byte ECHO_PIN = 6;

// FC-51 Infrared Sensor
const byte IR_PIN = A0;

// Vibration Motor Module
const byte MOTOR_PIN = 9;

// Three-Position Switch
const byte INDOOR_SWITCH_PIN = 2;
const byte OUTDOOR_SWITCH_PIN = 3;


// ============================================================
// 2. SYSTEM CONSTANTS
// ============================================================

// Ultrasonic Detection Range
const int MIN_DIST_CM = 30;

const int INDOOR_MAX_CM = 120;
const int OUTDOOR_MAX_CM = 200;

// Ultrasonic Measurement
const unsigned long ECHO_TIMEOUT = 30000UL;
const unsigned long ULTRASONIC_INTERVAL = 60UL;

// FC-51 Debounce
const unsigned long IR_DEBOUNCE_MS = 50UL;

// Serial Monitor
const unsigned long SERIAL_INTERVAL = 250UL;


// ============================================================
// 3. VIBRATION MOTOR CONFIGURATION
// ============================================================

// Assumption: HIGH = Motor ON
// Change these values if the module is active LOW.

const byte MOTOR_ON_LEVEL = HIGH;
const byte MOTOR_OFF_LEVEL = LOW;


// ============================================================
// 4. SYSTEM MODES
// ============================================================

enum SystemMode {
    MODE_OFF = 0,
    MODE_INDOOR = 1,
    MODE_OUTDOOR = 2
};


// ============================================================
// 5. ALERT LEVELS
// ============================================================

enum AlertLevel {
    ALERT_NONE = 0,
    ALERT_LOW = 1,
    ALERT_IR = 2,
    ALERT_MEDIUM = 3,
    ALERT_CRITICAL = 4
};

} // namespace SmartCane

#endif