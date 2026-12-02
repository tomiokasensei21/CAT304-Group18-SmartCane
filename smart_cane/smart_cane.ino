#include "ultrasonic.h"   
#include "ir_sensor.h"    

void setup() {
  Serial.begin(9600);
  setupUltrasonic();      
  setupIrSensor();        

void loop() {
  // 5. Run your ultrasonic code and get its distance + PWM
  UltrasonicReading ultra = updateUltrasonic();

  // 6. Run the second sensor code and get its reading
  int irValue = readIrSensor();

  // 7. Use both results together in one place
  Serial.print("Ultra cm: ");
  Serial.print(ultra.distanceCm, 1);
  Serial.print(" | PWM: ");
  Serial.print(ultra.pwmValue);
  Serial.print(" | IR: ");
  Serial.println(irValue);

  delay(100);
}