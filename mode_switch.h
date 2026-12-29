#ifndef MODE_SWITCH_H
#define MODE_SWITCH_H

#include <Arduino.h>
#include "SmartCaneConfig.h"

namespace SmartCane {

    // Initialise switch pins
    void setupModeSwitch();

    // Read selected operating mode
    SystemMode readSystemMode();

    // Get detection range based on selected mode
    int getMaximumDistance(SystemMode mode);

    // Get mode name for Serial Monitor
    const char* getModeName(SystemMode mode);

}

#endif
