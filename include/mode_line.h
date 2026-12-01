/*
 * mode_line.h
 *
 * Line follower mode ('L').
 * Two light sensors look at the floor. The robot drives forward while both
 * see the line and steers back toward the line when one of them loses it.
 */
#pragma once

#include <Arduino.h>

// Run one decision step. Call on every loop() pass while in line mode.
void followLine();
