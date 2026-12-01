/*
 * motors.cpp
 *
 * Implementation of the motor helpers declared in motors.h.
 */
#include "motors.h"
#include "config.h"

// Direction pin levels
#define DIR_FORWARD 0
#define DIR_BACKWARD 1

// Highest PWM value we ever send (out of 255). This caps the top speed
// of the robot, so "100 %" means PWM_MAX, not full power.
#define PWM_MAX 165

void motorsInit() {
  pinMode(L_DIR, OUTPUT);
  pinMode(R_DIR, OUTPUT);
  pinMode(L_PWM, OUTPUT);
  pinMode(R_PWM, OUTPUT);
}

void runMotor(int dir, int velocityPercent) {
  // Convert 0..100 % to a PWM value 0..PWM_MAX (the sign is handled below).
  int V = map(abs(velocityPercent), 0, 100, 0, PWM_MAX);

  // Direction: positive = forward, zero or negative = backward.
  if (velocityPercent > 0) {
    digitalWrite(dir, DIR_FORWARD);
  } else {
    digitalWrite(dir, DIR_BACKWARD);
  }

  // Speed: the DIR pin tells us which PWM pin belongs to this motor.
  if (dir == L_DIR) {
    analogWrite(L_PWM, V);
  }
  if (dir == R_DIR) {
    analogWrite(R_PWM, V);
  }
}

void run(int velocityPercent) {
  runMotor(L_DIR, velocityPercent);
  runMotor(R_DIR, velocityPercent);
}

void stop() {
  analogWrite(L_PWM, 0);
  analogWrite(R_PWM, 0);
}

void turn(char dir, int velocityPercent) {
  int v = abs(velocityPercent);
  if (dir == 'L') {
    // Turning left: the left (inner) wheel is slower.
    runMotor(L_DIR, v / 4);
    runMotor(R_DIR, v);
  }
  if (dir == 'R') {
    // Turning right: the right (inner) wheel is slower.
    runMotor(L_DIR, v);
    runMotor(R_DIR, v / 4);
  }
}

void rotate(char dir, int velocityPercent) {
  int v = abs(velocityPercent);
  if (dir == 'L') {
    // Rotate left: left wheel backwards, right wheel forwards.
    runMotor(L_DIR, -v);
    runMotor(R_DIR, v);
  }
  if (dir == 'R') {
    // Rotate right: left wheel forwards, right wheel backwards.
    runMotor(L_DIR, v);
    runMotor(R_DIR, -v);
  }
}
