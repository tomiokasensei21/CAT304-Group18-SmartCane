#ifndef VIBRATION_H
#define VIBRATION_H

#include "SmartCaneConfig.h"

namespace Vibration {

    void begin();

    void update(SmartCane::AlertLevel alert);

}

#endif
