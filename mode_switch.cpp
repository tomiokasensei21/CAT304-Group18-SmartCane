#include "mode_switch.h"

namespace SmartCane {

    // ==========================================
    // INITIALISE MODE SWITCH
    // ==========================================

    void setupModeSwitch() {

        pinMode(INDOOR_SWITCH_PIN, INPUT_PULLUP);

        pinMode(OUTDOOR_SWITCH_PIN, INPUT_PULLUP);

    }


    // ==========================================
    // READ SELECTED MODE
    // ==========================================

    SystemMode readSystemMode() {

        bool indoorSelected =
            (digitalRead(INDOOR_SWITCH_PIN) == LOW);

        bool outdoorSelected =
            (digitalRead(OUTDOOR_SWITCH_PIN) == LOW);


        // Indoor mode
        if (indoorSelected && !outdoorSelected) {
            return MODE_INDOOR;
        }


        // Outdoor mode
        if (!indoorSelected && outdoorSelected) {
            return MODE_OUTDOOR;
        }


        // System OFF
        if (!indoorSelected && !outdoorSelected) {
            return MODE_OFF;
        }


        // Both switches LOW
        return MODE_INVALID;

    }


    // ==========================================
    // GET MAXIMUM DETECTION DISTANCE
    // ==========================================

    int getMaximumDistance(SystemMode mode) {

        if (mode == MODE_INDOOR) {
            return INDOOR_MAX_CM;
        }

        if (mode == MODE_OUTDOOR) {
            return OUTDOOR_MAX_CM;
        }

        return 0;

    }


    // ==========================================
    // GET MODE NAME
    // ==========================================

    const char* getModeName(SystemMode mode) {

        if (mode == MODE_INDOOR) {
            return "INDOOR";
        }

        if (mode == MODE_OUTDOOR) {
            return "OUTDOOR";
        }

        if (mode == MODE_INVALID) {
            return "INVALID SWITCH";
        }

        return "OFF";

    }

}
