/*
 * mode_collision.h
 *
 * Collision avoidance mode ('C').
 * The robot drives forward. When a bumper is pressed it runs this
 * maneuver: stop -> back up -> stop -> rotate away from the obstacle for
 * a random time -> drive forward again.
 *
 * It is a non-blocking state machine: every call to avoidCollision() does
 * a small amount of work and returns, so the remote is still polled.
 */
#pragma once

#include <Arduino.h>

// Run one step of the state machine. Call on every loop() pass while in
// collision mode.
void avoidCollision();

// Go back to the "driving forward" state. Call when entering the mode.
void collisionReset();
