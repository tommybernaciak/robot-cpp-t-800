/*
 * mode_remote.h
 *
 * Remote control mode ('R').
 * The IR remote drives the robot:
 *   key 80 = forward (keeps driving until the next key)
 *   key 81 = backward for 500 ms
 *   key 85 = rotate left for 500 ms
 *   key 86 = rotate right for 500 ms
 *   key 87 = stop
 */
#pragma once

#include <Arduino.h>

// React to one remote key press (the RC5 command number).
void handleRemoteControlKey(byte command);

// Stop a timed move once its time is up. Call on every loop() pass
// while in remote control mode.
void remoteControl();

// Cancel any timed move. Call when the mode changes.
void remoteReset();
