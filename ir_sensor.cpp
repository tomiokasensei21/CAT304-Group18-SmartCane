
#include "ir_sensor.h"

namespace IRSensor {

// ============================================================
// IR SENSOR STATE VARIABLES
// ============================================================

bool initialized = false;

bool lastRawState = false;
bool stableState = false;

unsigned long lastChangeTime = 0;


// ============================================================
// INITIALIZE FC-51 SENSOR
// ============================================================

void begin() {

    pinMode(SmartCane::IR_PIN, INPUT);

    reset();
}


// ============================================================
// RESET IR SENSOR STATE
// ============================================================

void reset() {

    initialized = false;

    lastRawState = false;
    stableState = false;

    lastChangeTime = 0;
}


// ============================================================
// READ FC-51 WITH 50 ms TEMPORAL DEBOUNCE
//
// LOW  = Object detected
// HIGH = No object detected
// ============================================================

bool isDetected() {

    bool rawDetection =
        (digitalRead(SmartCane::IR_PIN) == LOW);

    unsigned long currentTime = millis();


    // Initialize the first raw reading.
    // Do not accept it immediately.

    if (!initialized) {

        lastRawState = rawDetection;

        stableState = false;

        lastChangeTime = currentTime;

        initialized = true;
    }


    // Detect raw signal changes.

    if (rawDetection != lastRawState) {

        lastRawState = rawDetection;

        lastChangeTime = currentTime;
    }


    // Accept the reading only after
    // remaining stable for 50 ms.

    if (
        currentTime - lastChangeTime >=
        SmartCane::IR_DEBOUNCE_MS
    ) {

        stableState = lastRawState;
    }


    return stableState;
}

} // namespace IRSensor