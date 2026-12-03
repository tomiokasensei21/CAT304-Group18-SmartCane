#include "ultrasonic.h"
// #include "ir_sensor.h"

void setup() {
  Serial.begin(9600);
  setupUltrasonic();
  // setupIrSensor();
}

void loop() {
  UltrasonicReading ultra = updateUltrasonic();
  // int irValue = readIrSensor();

  Serial.print("Ultra cm: ");
  if (ultra.distanceCm < 0) {
    Serial.print("Timeout");
  } else {
    Serial.print(ultra.distanceCm, 1);
  }

  Serial.print(" | Mode: ");
  Serial.print(ultra.isOutdoorMode ? "OUTDOOR" : "INDOOR");

  Serial.print(" | PWM: ");
  Serial.print(ultra.pwmValue);

  // When IR is enabled, print it on the same line:
  // Serial.print(" | IR: ");
  // Serial.print(irValue);

  // Use Serial.println() for one reading per line (recommended),
  // or Serial.print(" | ") to stream everything on one horizontal line.
  Serial.println();

  delay(100);
}