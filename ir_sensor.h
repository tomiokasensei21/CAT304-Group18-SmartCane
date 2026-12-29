
#ifndef IR_SENSOR_H
#define IR_SENSOR_H

#include "SmartCaneConfig.h"

namespace IRSensor {

    void begin();

    void reset();

    bool isDetected();

}

#endif
