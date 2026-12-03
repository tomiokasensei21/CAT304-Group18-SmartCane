#ifndef ULTRASONIC_H
#define ULTRASONIC_H

#include <Arduino.h>

const int TRIG_PIN = 10;
const int ECHO_PIN = 9;
const int MOTOR_PIN = 6;
const int SWITCH_PIN = 2;

const int MIN_DIST_CM = 30;
const int INDOOR_MAX_CM = 120;
const int OUTDOOR_MAX_CM = 200;

struct UltrasonicReading {
  bool isOutdoorMode;
  int maxDistCm;
  float distanceCm;
  int pwmValue;
};

inline void setupUltrasonic() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(MOTOR_PIN, OUTPUT);
  pinMode(SWITCH_PIN, INPUT_PULLUP);
  analogWrite(MOTOR_PIN, 0);
}

inline long measureDurationMicros() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  return pulseIn(ECHO_PIN, HIGH, 30000);
}

inline float getDistanceCm() {
  long duration = measureDurationMicros();
  if (duration == 0) {
    return -1.0f;
  }
  return (duration * 0.0343f) / 2.0f;
}

inline int calculatePwm(float distanceCm, int maxDistCm) {
  if (distanceCm < 0 || distanceCm > maxDistCm) {
    return 0;
  }
  if (distanceCm <= MIN_DIST_CM) {
    return 255;
  }
  long pwm = map((long)distanceCm, MIN_DIST_CM, maxDistCm, 255, 60);
  return (int)constrain(pwm, 60, 255);
}

inline UltrasonicReading updateUltrasonic() {
  UltrasonicReading reading;
  reading.isOutdoorMode = (digitalRead(SWITCH_PIN) == LOW);
  reading.maxDistCm = reading.isOutdoorMode ? OUTDOOR_MAX_CM : INDOOR_MAX_CM;
  reading.distanceCm = getDistanceCm();
  reading.pwmValue = calculatePwm(reading.distanceCm, reading.maxDistCm);

  analogWrite(MOTOR_PIN, reading.pwmValue);
  return reading;
}

#endif