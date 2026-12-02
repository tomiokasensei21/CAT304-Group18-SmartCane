const int TRIG_PIN = 10;
const int ECHO_PIN = 9;
const int MOTOR_PIN = 6;  // Use a PWM (~) pin such as 6 or 11
const int SWITCH_PIN = 2; // Button or toggle switch to GND

const int MIN_DIST_CM = 30; // Full strength at or below 30 cm

long measureDurationMicros() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // 30,000 us (~5 m max) timeout prevents long hangs when no echo returns
  return pulseIn(ECHO_PIN, HIGH, 30000);
}

float getDistanceCm() {
  long duration = measureDurationMicros();
  if (duration == 0) {
    return -1.0; // No echo / out of range
  }
  return (duration * 0.0343f) / 2.0f;
}

int calculatePwm(float distanceCm, int maxDistCm) {
  if (distanceCm < 0 || distanceCm > maxDistCm) {
    return 0;
  }
  if (distanceCm <= MIN_DIST_CM) {
    return 255;
  }
  // Farther away = lighter vibration; closer = stronger vibration
  long pwm = map((long)distanceCm, MIN_DIST_CM, maxDistCm, 255, 60);
  return (int)constrain(pwm, 60, 255);
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(MOTOR_PIN, OUTPUT);
  pinMode(SWITCH_PIN, INPUT_PULLUP);
  analogWrite(MOTOR_PIN, 0);
}

void loop() {
  // LOW = switch/button pressed or toggled to GND -> Outdoor (200 cm)
  // HIGH = unpressed/open -> Indoor (120 cm)
  bool isOutdoorMode = (digitalRead(SWITCH_PIN) == LOW);
  int maxDistCm = isOutdoorMode ? 200 : 120;

  float distCm = getDistanceCm();
  int pwmValue = calculatePwm(distCm, maxDistCm);

  analogWrite(MOTOR_PIN, pwmValue);

  if (distCm < 0) {
    Serial.print("Mode: ");
    Serial.print(isOutdoorMode ? "Outdoor (200cm)" : "Indoor (120cm)");
    Serial.println(" | Distance: Out of range / No echo | PWM: 0");
  } else {
    Serial.print("Mode: ");
    Serial.print(isOutdoorMode ? "Outdoor (200cm)" : "Indoor (120cm)");
    Serial.print(" | Distance: ");
    Serial.print(distCm, 1);
    Serial.print(" cm | PWM: ");
    Serial.println(pwmValue);
  }

  delay(100);
}