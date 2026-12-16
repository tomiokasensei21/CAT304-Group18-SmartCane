#include <Arduino.h>

// ============================================================
// SMART CANE PROJECT
// RELIABILITY-AWARE DUAL-SENSOR SMART CANE
// Main Integration File
// ============================================================

// Include all module header files
#include "SmartCaneConfig.h"
#include "mode_switch.h"
#include "ultrasonic.h"
#include "ir_sensor.h"
#include "vibration.h"

using namespace SmartCane;


// ============================================================
// 1. GLOBAL SYSTEM VARIABLES
// ============================================================

// Operating mode
SystemMode currentMode = MODE_OFF;
SystemMode previousMode = MODE_INVALID;

bool modeInitialized = false;

// Detection information
float currentDistance = -1.0;

AlertLevel ultrasonicAlert = ALERT_NONE;
AlertLevel finalAlert = ALERT_NONE;

bool irDetected = false;

// Timing variables
bool forceUltrasonicRead = true;

unsigned long lastUltrasonicRead = 0;
unsigned long lastSerialUpdate = 0;


// ============================================================
// 2. FUNCTION DECLARATIONS
// ============================================================

AlertLevel combineSensorAlerts(
    AlertLevel ultrasonicAlertLevel,
    bool irObjectDetected
);

const char* getAlertName(AlertLevel alert);

void displaySensorStatus(
    SystemMode mode,
    float distanceCm,
    int maxDistance,
    bool irObjectDetected,
    AlertLevel ultrasonicAlertLevel,
    AlertLevel finalAlertLevel
);


// ============================================================
// 3. SENSOR INTEGRATION AND ALERT PRIORITY
// ============================================================

AlertLevel combineSensorAlerts(
    AlertLevel ultrasonicAlertLevel,
    bool irObjectDetected
) {

    // HC-SR04 takes priority when it detects an obstacle
    // within its active detection range.

    if (ultrasonicAlertLevel != ALERT_NONE) {
        return ultrasonicAlertLevel;
    }

    // FC-51 provides supplementary object detection.

    if (irObjectDetected) {
        return ALERT_IR;
    }

    return ALERT_NONE;
}


// ============================================================
// 4. ALERT NAME
// ============================================================

const char* getAlertName(AlertLevel alert) {

    switch (alert) {

        case ALERT_LOW:
            return "LOW - SINGLE PULSE";

        case ALERT_MEDIUM:
            return "MEDIUM - DOUBLE PULSE";

        case ALERT_IR:
            return "IR - TRIPLE PULSE";

        case ALERT_CRITICAL:
            return "CRITICAL - CONTINUOUS";

        default:
            return "NO ALERT";
    }
}


// ============================================================
// 5. SERIAL MONITOR DISPLAY
// ============================================================

void displaySensorStatus(
    SystemMode mode,
    float distanceCm,
    int maxDistance,
    bool irObjectDetected,
    AlertLevel ultrasonicAlertLevel,
    AlertLevel finalAlertLevel
) {

    // Display operating mode
    Serial.print("Mode: ");
    Serial.print(getModeName(mode));

    if (mode == MODE_INVALID) {
        Serial.print(" | WARNING: Check switch wiring");
    }

    // Display ultrasonic sensor information
    Serial.print(" | Ultra: ");

    if (mode == MODE_OFF || mode == MODE_INVALID) {

        Serial.print("Disabled");

    } else if (distanceCm < 0) {

        Serial.print("Timeout");

    } else {

        Serial.print(distanceCm, 1);
        Serial.print(" cm");
    }

    // Display maximum detection range
    Serial.print(" | Max: ");

    if (maxDistance == 0) {

        Serial.print("--");

    } else {

        Serial.print(maxDistance);
        Serial.print(" cm");
    }

    // Display IR sensor information
    Serial.print(" | IR: ");

    if (mode == MODE_OFF || mode == MODE_INVALID) {

        Serial.print("Disabled");

    } else {

        Serial.print(
            irObjectDetected ? "DETECTED" : "CLEAR"
        );
    }

    // Display ultrasonic alert
    Serial.print(" | Ultra Alert: ");
    Serial.print(getAlertName(ultrasonicAlertLevel));

    // Display final alert
    Serial.print(" | Final Alert: ");
    Serial.println(getAlertName(finalAlertLevel));
}


// ============================================================
// 6. SETUP
// ============================================================

void setup() {

    Serial.begin(9600);

    // Initialise all hardware modules
    Ultrasonic::begin();

    IRSensor::begin();

    setupModeSwitch();

    Vibration::begin();


    // Display system information
    Serial.println();

    Serial.println("================================");
    Serial.println("       SMART CANE SYSTEM");
    Serial.println("================================");

    Serial.println("HC-SR04 Ultrasonic: READY");
    Serial.println("FC-51 Infrared: READY");
    Serial.println("Vibration Module: READY");
    Serial.println("Mode Switch: READY");

    Serial.println("--------------------------------");

    Serial.println("Indoor Range: 120 cm");
    Serial.println("Outdoor Range: 200 cm");
    Serial.println("Critical Threshold: 30 cm");

    Serial.print("IR Debounce: ");
    Serial.print(IR_DEBOUNCE_MS);
    Serial.println(" ms");

    Serial.print("Ultrasonic Echo Timeout: ");
    Serial.print(ECHO_TIMEOUT);
    Serial.println(" us");

    Serial.println("--------------------------------");
    Serial.println("System Initialised");
    Serial.println("================================");
}


// ============================================================
// 7. MAIN LOOP
// ============================================================

void loop() {

    unsigned long currentTime = millis();


    // --------------------------------------------------------
    // STEP 1: READ SELECTED OPERATING MODE
    // --------------------------------------------------------

    currentMode = readSystemMode();


    // --------------------------------------------------------
    // STEP 2: HANDLE MODE CHANGES
    // --------------------------------------------------------

    if (!modeInitialized || currentMode != previousMode) {

        previousMode = currentMode;
        modeInitialized = true;

        // Request a fresh ultrasonic reading
        // when an active mode starts.

        forceUltrasonicRead = true;

        // Clear previous sensor information.

        ultrasonicAlert = ALERT_NONE;

        currentDistance = -1.0;

        irDetected = false;

        finalAlert = ALERT_NONE;

        // Reset IR debounce history.

        IRSensor::reset();
    }


    // Get maximum ultrasonic detection distance
    // based on the selected operating mode.

    int maxDistance = getMaximumDistance(currentMode);


    // --------------------------------------------------------
    // STEP 3: HANDLE OFF AND INVALID MODES
    // --------------------------------------------------------

    if (currentMode == MODE_OFF ||
        currentMode == MODE_INVALID) {

        // Disable sensor alerts
        irDetected = false;

        ultrasonicAlert = ALERT_NONE;

        currentDistance = -1.0;

        finalAlert = ALERT_NONE;

        // Keep the vibration motor OFF.
        // The sensors are not read in these modes.
    }


    // --------------------------------------------------------
    // STEP 4: HANDLE ACTIVE MODES
    // --------------------------------------------------------

    else {

        // ----------------------------------------------------
        // STEP 4A: READ FC-51 IR SENSOR
        // ----------------------------------------------------

        irDetected = IRSensor::isDetected();


        // ----------------------------------------------------
        // STEP 4B: READ HC-SR04 ULTRASONIC SENSOR
        // ----------------------------------------------------

        if (
            forceUltrasonicRead ||
            currentTime - lastUltrasonicRead >=
            ULTRASONIC_INTERVAL
        ) {

            // Measure obstacle distance

            currentDistance = Ultrasonic::readDistanceCm();

            lastUltrasonicRead = millis();

            forceUltrasonicRead = false;


            // Classify ultrasonic detection

            ultrasonicAlert = Ultrasonic::classifyDistance(
                currentDistance,
                maxDistance
            );
        }


        // ----------------------------------------------------
        // STEP 4C: COMBINE SENSOR ALERTS
        // ----------------------------------------------------

        finalAlert = combineSensorAlerts(
            ultrasonicAlert,
            irDetected
        );
    }


    // --------------------------------------------------------
    // STEP 5: UPDATE VIBRATION MOTOR
    // --------------------------------------------------------

    Vibration::update(finalAlert);


    // --------------------------------------------------------
    // STEP 6: DISPLAY SERIAL MONITOR INFORMATION
    // --------------------------------------------------------

    if (
        millis() - lastSerialUpdate >= SERIAL_INTERVAL
    ) {

        lastSerialUpdate = millis();

        displaySensorStatus(
            currentMode,
            currentDistance,
            maxDistance,
            irDetected,
            ultrasonicAlert,
            finalAlert
        );
    }
}


// ============================================================
// END OF MAIN INTEGRATION FILE
// ============================================================
