/*
 * mode_remote.cpp
 *
 * Remote control mode. See mode_remote.h for the key list.
 */
#include "mode_remote.h"
#include "motors.h"

// How long the backward and rotate moves last.
#define RC_MOVE_MS 500

// State of the current timed move (private to this file).
static bool rcMoveTimed = false;        // true while a timed move is running
static unsigned long rcMoveStart = 0;   // when it started (ms)

// Begin timing a move; remoteControl() will stop it after RC_MOVE_MS.
static void startTimedMove() {
  rcMoveTimed = true;
  rcMoveStart = millis();
}

void remoteReset() {
  rcMoveTimed = false;
}

void handleRemoteControlKey(byte command) {
  switch (command) {
    case 80:  // forward, keeps driving until the next key
      run(35);
      rcMoveTimed = false;
      break;
    case 81:  // backward for RC_MOVE_MS
      run(-20);
      startTimedMove();
      break;
    case 85:  // rotate left for RC_MOVE_MS
      rotate('L', 30);
      startTimedMove();
      break;
    case 86:  // rotate right for RC_MOVE_MS
      rotate('R', 30);
      startTimedMove();
      break;
    case 87:  // stop
      stop();
      rcMoveTimed = false;
      break;
  }
}

void remoteControl() {
  // End a timed move when its time is up.
  if (rcMoveTimed && millis() - rcMoveStart >= RC_MOVE_MS) {
    stop();
    rcMoveTimed = false;
  }
}
