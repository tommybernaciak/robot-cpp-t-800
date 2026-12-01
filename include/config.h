/*
 * config.h
 *
 * Hardware configuration
 */
#pragma once

// ---- Motors ----
// Each motor has a PWM pin (speed) and a DIR pin (direction).
#define L_PWM 5   // left motor speed (PWM)
#define L_DIR 4   // left motor direction
#define R_PWM 6   // right motor speed (PWM)
#define R_DIR 9   // right motor direction

// ---- Collision (bumper) sensors ----
// Digital inputs with pull-up: they read LOW when the bumper is pressed.
#define L_SIDE_SENSOR A2
#define R_SIDE_SENSOR A3

// ---- Line sensors ----
// Analog inputs: a reading above IN_LINE_BORDER_VALUE means "on the line".
#define R_LIGHT_SENSOR A0
#define L_LIGHT_SENSOR A1
#define IN_LINE_BORDER_VALUE 900

// ---- IR remote control (RC5 protocol) ----
#define RC_PIN 3

// ---- Mode indicator LEDs ----
#define RED_LED_PIN    12  // remote control mode
#define GREEN_LED_PIN   8  // collision avoidance mode
#define YELLOW_LED_PIN  7  // line follower mode
