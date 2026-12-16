 #include "vibration.h"

namespace Vibration {

// ============================================================
// VIBRATION TIMING CONFIGURATION
// ============================================================

const unsigned long PULSE_ON_TIME = 300;
const unsigned long PULSE_GAP_TIME = 150;
const unsigned long CYCLE_GAP_TIME = 700;

// ============================================================
// INTERNAL VARIABLES
// ============================================================

static SmartCane::AlertLevel previousAlert = SmartCane::ALERT_NONE;

static byte currentStep = 0;

static unsigned long previousMillis = 0;

// ============================================================
// PATTERN CONFIGURATION
// ============================================================

// LOW       = 2 steps (ON, OFF)
// MEDIUM    = 4 steps (ON, OFF, ON, OFF)
// IR        = 6 steps (ON, OFF, ON, OFF, ON, OFF)

static byte getStepCount(SmartCane::AlertLevel alert) {

    switch (alert) {

        case SmartCane::ALERT_LOW:
            return 2;

        case SmartCane::ALERT_MEDIUM:
            return 4;

        case SmartCane::ALERT_IR:
            return 6;

        default:
            return 0;
    }
}

// ============================================================
// CHECK MOTOR STATE
// ============================================================

static bool isMotorOn(SmartCane::AlertLevel alert, byte step) {

    if (alert == SmartCane::ALERT_LOW) {
        return (step == 0);
    }

    if (alert == SmartCane::ALERT_MEDIUM) {
        return (step == 0 || step == 2);
    }

    if (alert == SmartCane::ALERT_IR) {
        return (step == 0 || step == 2 || step == 4);
    }

    return false;
}

// ============================================================
// GET CURRENT STEP DURATION
// ============================================================

static unsigned long getStepDuration(
    SmartCane::AlertLevel alert,
    byte step
) {

    byte stepCount = getStepCount(alert);

    // Last OFF step has a longer pause before repeating.
    if (step == stepCount - 1) {
        return CYCLE_GAP_TIME;
    }

    // ON steps
    if (step % 2 == 0) {
        return PULSE_ON_TIME;
    }

    // OFF gaps between pulses
    return PULSE_GAP_TIME;
}

// ============================================================
// BEGIN VIBRATION MODULE
// ============================================================

void begin() {

    pinMode(SmartCane::MOTOR_PIN, OUTPUT);

    digitalWrite(
        SmartCane::MOTOR_PIN,
        SmartCane::MOTOR_OFF_LEVEL
    );

    previousAlert = SmartCane::ALERT_NONE;
    currentStep = 0;
    previousMillis = millis();
}

// ============================================================
// UPDATE VIBRATION PATTERN
// ============================================================

void update(SmartCane::AlertLevel alert) {

    unsigned long currentMillis = millis();

    // --------------------------------------------------------
    // Reset pattern when alert level changes
    // --------------------------------------------------------

    if (alert != previousAlert) {

        previousAlert = alert;

        currentStep = 0;

        previousMillis = currentMillis;

        digitalWrite(
            SmartCane::MOTOR_PIN,
            SmartCane::MOTOR_OFF_LEVEL
        );
    }

    // --------------------------------------------------------
    // ALERT_NONE: Motor OFF
    // --------------------------------------------------------

    if (alert == SmartCane::ALERT_NONE) {

        digitalWrite(
            SmartCane::MOTOR_PIN,
            SmartCane::MOTOR_OFF_LEVEL
        );

        return;
    }

    // --------------------------------------------------------
    // ALERT_CRITICAL: Continuous vibration
    // --------------------------------------------------------

    if (alert == SmartCane::ALERT_CRITICAL) {

        digitalWrite(
            SmartCane::MOTOR_PIN,
            SmartCane::MOTOR_ON_LEVEL
        );

        return;
    }

    // --------------------------------------------------------
    // LOW, MEDIUM AND IR PATTERNS
    // --------------------------------------------------------

    byte stepCount = getStepCount(alert);

    if (stepCount == 0) {

        digitalWrite(
            SmartCane::MOTOR_PIN,
            SmartCane::MOTOR_OFF_LEVEL
        );

        return;
    }

    // Check whether the current step has finished.
    unsigned long duration = getStepDuration(
        alert,
        currentStep
    );

    if (currentMillis - previousMillis >= duration) {

        previousMillis = currentMillis;

        currentStep++;

        // Repeat pattern after completing all steps.
        if (currentStep >= stepCount) {
            currentStep = 0;
        }
    }

    // Set motor ON or OFF according to current step.
    digitalWrite(
        SmartCane::MOTOR_PIN,
        isMotorOn(alert, currentStep)
            ? SmartCane::MOTOR_ON_LEVEL
            : SmartCane::MOTOR_OFF_LEVEL
    );
}

} // namespace Vibration
