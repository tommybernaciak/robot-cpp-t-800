/*
 * motors.h
 *
 * Low-level control of the two drive motors.
 * All speeds are in percent: 0..100. A negative value means "backwards"
 * where the function accepts a signed speed.
 */
#pragma once

#include <Arduino.h>

// Drive one motor. `dir` is the motor's DIR pin (L_DIR or R_DIR), which also
// tells the function which motor to drive. Sign of the speed = direction.
void runMotor(int dir, int velocityPercent);

// Drive both motors at the same speed (negative = backwards).
void run(int velocityPercent);

// Stop both motors (PWM to 0).
void stop();

// Drive forward in a curve. The motor on the inside of the turn runs at
// a quarter of the speed of the outer one. dir: 'L' or 'R'.
void turn(char dir, int velocityPercent);

// Spin on the spot: one motor forward, the other backwards. dir: 'L' or 'R'.
void rotate(char dir, int velocityPercent);

// Configure the motor pins as outputs. Call once from setup().
void motorsInit();
