/*
 * mode_collision.cpp
 *
 * Collision avoidance mode. See mode_collision.h for the overview.
 */
#include "mode_collision.h"
#include "config.h"
#include "motors.h"

// The steps of the maneuver, in the order they happen.
enum CollisionState {
  CS_DRIVE,              // driving forward, watching the bumpers
  CS_STOP_BEFORE_BACK,   // short pause after the hit
  CS_BACK,               // reversing
  CS_STOP_BEFORE_ROTATE, // short pause before turning
  CS_ROTATE              // rotating away from the obstacle
};

// State of the maneuver (private to this file).
static CollisionState collisionState = CS_DRIVE;
static unsigned long collisionStepStart = 0;  // when the current step began (ms)
static unsigned long collisionRotateMs = 0;   // how long to rotate (random)
static char collisionRotateDir = 'R';         // which way to rotate

// Switch to a new step and remember when it started.
static void setCollisionState(CollisionState state) {
  collisionState = state;
  collisionStepStart = millis();
}

void collisionReset() {
  setCollisionState(CS_DRIVE);
}

void avoidCollision() {
  // Time spent in the current step.
  unsigned long elapsed = millis() - collisionStepStart;

  switch (collisionState) {
    case CS_DRIVE: {
      // Bumpers read LOW when pressed.
      bool leftHit = digitalRead(L_SIDE_SENSOR) == LOW;
      bool rightHit = digitalRead(R_SIDE_SENSOR) == LOW;
      if (leftHit || rightHit) {
        // Turn away from the side that was hit.
        collisionRotateDir = leftHit ? 'R' : 'L';
        // Random rotation time: 210..390 ms, so the robot does not get
        // stuck repeating the same pattern.
        collisionRotateMs = 200 + random(1, 20) * 10;
        stop();
        setCollisionState(CS_STOP_BEFORE_BACK);
      } else {
        run(50);  // nothing hit: keep driving forward
      }
      break;
    }
    case CS_STOP_BEFORE_BACK:
      // Pause 200 ms, then start reversing.
      if (elapsed >= 200) {
        run(-20);
        setCollisionState(CS_BACK);
      }
      break;
    case CS_BACK:
      // Reverse for 1 s, then stop.
      if (elapsed >= 1000) {
        stop();
        setCollisionState(CS_STOP_BEFORE_ROTATE);
      }
      break;
    case CS_STOP_BEFORE_ROTATE:
      // Pause 200 ms, then start rotating.
      if (elapsed >= 200) {
        rotate(collisionRotateDir, 30);
        setCollisionState(CS_ROTATE);
      }
      break;
    case CS_ROTATE:
      // After the random time, go back to driving. The motors are not
      // stopped here: CS_DRIVE sets the speed on its next pass.
      if (elapsed >= collisionRotateMs) {
        setCollisionState(CS_DRIVE);
      }
      break;
  }
}
