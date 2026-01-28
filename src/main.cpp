#include <Arduino.h>

// RF input pins
#define CH1_PIN 3   // Throttle (forward/back)
#define CH2_PIN 2   // Steering (left/right)

// Motor pins
#define L_FWD 6
#define L_REV 5
#define R_FWD 10
#define R_REV 11

volatile uint16_t ch1 = 1500;
volatile uint16_t ch2 = 1500;
volatile uint32_t ch1_start, ch2_start;

// Read RF pulse width
void ch1ISR() {
  if (digitalRead(CH1_PIN))
    ch1_start = micros();
  else
    ch1 = micros() - ch1_start;
}

void ch2ISR() {
  if (digitalRead(CH2_PIN))
    ch2_start = micros();
  else
    ch2 = micros() - ch2_start;
}

// Drive a motor safely
void driveMotor(int pwm, int fwdPin, int revPin) {
  pwm = constrain(pwm, -255, 255);

  if (pwm > 0) {
    analogWrite(fwdPin, pwm);
    analogWrite(revPin, 0);
  } else {
    analogWrite(fwdPin, 0);
    analogWrite(revPin, -pwm);
  }
}

void setup() {
  pinMode(CH1_PIN, INPUT);
  pinMode(CH2_PIN, INPUT);

  pinMode(L_FWD, OUTPUT);
  pinMode(L_REV, OUTPUT);
  pinMode(R_FWD, OUTPUT);
  pinMode(R_REV, OUTPUT);

  attachInterrupt(digitalPinToInterrupt(CH1_PIN), ch1ISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(CH2_PIN), ch2ISR, CHANGE);
}

void loop() {
  // Convert RF pulse to speed
  int throttle = map(ch1, 1000, 2000, -255, 255);
  int steering = map(ch2, 1000, 2000, -255, 255);

  // Small deadzone
  if (abs(throttle) < 20) throttle = 0;
  if (abs(steering) < 20) steering = 0;

  // Motor mixing
  int leftMotor  = throttle + steering;
  int rightMotor = throttle - steering;

  // Drive motors
  driveMotor(leftMotor, L_FWD, L_REV);
  driveMotor(rightMotor, R_FWD, R_REV);
}