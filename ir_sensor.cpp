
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

}


// ============================================================
// READ FC-51 SENSOR WITH DEBOUNCE
// LOW  = Object detected
// HIGH = No object detected
// ============================================================

bool isDetected() {

    // Read digital output
    bool rawDetection =
        (digitalRead(SmartCane::IR_PIN) == LOW);

    unsigned long currentTime = millis();


    // Initialize first reading
    if (!initialized) {

        lastRawState = rawDetection;
        stableState = rawDetection;

        lastChangeTime = currentTime;

        initialized = true;
    }


    // Detect output changes
    if (rawDetection != lastRawState) {

        lastRawState = rawDetection;

        lastChangeTime = currentTime;
    }


    // Accept reading after stable period
    if (
        currentTime - lastChangeTime >=
        SmartCane::IR_DEBOUNCE_MS
    ) {

        stableState = lastRawState;
    }


    return stableState;
}

} // namespace IRSensor