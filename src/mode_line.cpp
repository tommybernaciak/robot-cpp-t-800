/*
 * mode_line.cpp
 *
 * Line follower mode. See mode_line.h for the overview.
 */
#include "mode_line.h"
#include "config.h"
#include "motors.h"

// True if the sensor reading is above the "on the line" threshold.
static boolean isInLine(int sensor) {
  if (analogRead(sensor) > IN_LINE_BORDER_VALUE) {
    return 1;
  } else {
    return 0;
  }
}

void followLine() {
  if (isInLine(L_LIGHT_SENSOR) && isInLine(R_LIGHT_SENSOR)) {
    // Both sensors on the line: go straight.
    run(25);
  } else if (!isInLine(R_LIGHT_SENSOR)) {
    // Right sensor left the line: the line is to the left, so steer left.
    turn('L', 15);
  } else if (!isInLine(L_LIGHT_SENSOR)) {
    // Left sensor left the line: the line is to the right, so steer right.
    turn('R', 15);
  }
}
