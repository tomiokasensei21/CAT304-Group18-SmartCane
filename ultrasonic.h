
#ifndef ULTRASONIC_H
#define ULTRASONIC_H

#include "SmartCaneConfig.h"

namespace Ultrasonic {

    void begin();

    float readDistanceCm();

    SmartCane::AlertLevel classifyDistance(
        float distanceCm,
        int maxDistanceCm
    );

}

#endif
