
#include <Arduino.h>
#include "ultrasonic.h"

namespace Ultrasonic {

    // Initialize HC-SR04 sensor pins
    void begin() {

        pinMode(SmartCane::TRIG_PIN, OUTPUT);
        pinMode(SmartCane::ECHO_PIN, INPUT);

        digitalWrite(SmartCane::TRIG_PIN, LOW);
    }


    // Read obstacle distance in centimetres
    float readDistanceCm() {

        // Ensure trigger starts LOW
        digitalWrite(SmartCane::TRIG_PIN, LOW);
        delayMicroseconds(2);

        // Send 10 microsecond trigger pulse
        digitalWrite(SmartCane::TRIG_PIN, HIGH);
        delayMicroseconds(10);
        digitalWrite(SmartCane::TRIG_PIN, LOW);

        // Measure echo duration
        unsigned long duration = pulseIn(
            SmartCane::ECHO_PIN,
            HIGH,
            SmartCane::ECHO_TIMEOUT
        );

        // Handle timeout or missing echo
        if (duration == 0) {
            return -1.0;
        }

        // Convert echo duration into centimetres
        float distanceCm = (duration * 0.0343) / 2.0;

        return distanceCm;
    }


    // Classify measured distance
    SmartCane::AlertLevel classifyDistance(
        float distanceCm,
        int maxDistanceCm
    ) {

        // Invalid reading or outside detection range
        if (distanceCm <= 0 || distanceCm > maxDistanceCm) {
            return SmartCane::ALERT_NONE;
        }

        // Critical distance: 30 cm or closer
        if (distanceCm <= SmartCane::MIN_DIST_CM) {
            return SmartCane::ALERT_CRITICAL;
        }

        // Calculate dynamic medium boundary
        int mediumBoundary =
            (SmartCane::MIN_DIST_CM + maxDistanceCm) / 2;

        if (distanceCm <= mediumBoundary) {
            return SmartCane::ALERT_MEDIUM;
        }

        // Remaining valid distance
        return SmartCane::ALERT_LOW;
    }

}
