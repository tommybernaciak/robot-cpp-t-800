/*
 * main.cpp
 *
 * Entry point of the T-800 robot firmware.
 *
 * The robot has four modes, selected with keys on an RC5 IR remote:
 *   'S' - Stop              (remote key 12)
 *   'R' - Remote control    (remote key 107, red LED)
 *   'C' - Collision avoid   (remote key 108, green LED)
 *   'L' - Line follower     (remote key 109, yellow LED)
 *
 * This file only does the "glue" work: read the remote, switch modes and
 * call the code of the active mode on every pass of loop().
 * The details of each part live in their own files:
 *   config.h          pin numbers
 *   motors.*          driving the motors
 *   led_signal.*      mode-change LED blink
 *   mode_remote.*     remote control mode
 *   mode_collision.*  collision avoidance mode
 *   mode_line.*       line follower mode
 *
 * Nothing in the project uses delay(): all waiting is done with millis()
 * timers, so loop() runs fast and the remote is always polled.
 */
#include <Arduino.h>
#include <RC5.h>

#include "config.h"
#include "motors.h"
#include "led_signal.h"
#include "mode_remote.h"
#include "mode_collision.h"
#include "mode_line.h"

// Decoder for the IR remote. It has no interrupts, so rc5.read() must be
// called very often (once per loop() pass).
RC5 rc5(RC_PIN);

// Current mode: 'S' = Stop, 'R' = remote control, 'C' = collision,
// 'L' = line follower.
char MODE = 'S';

// Switch to a new mode and show it with the LED (use NO_LED for none).
void setMode(char newMode, int ledPin) {
  // A held key sends the same frame again and again; ignore the repeats.
  if (newMode == MODE) {
    return;
  }

  stop();                // never carry the old mode's movement over
  MODE = newMode;

  // Reset the state of the modes that keep state, so each mode starts clean.
  remoteReset();
  collisionReset();

  // Blink the mode's LED (or just turn the old LED off for Stop mode).
  if (ledPin != NO_LED) {
    startLedSignal(ledPin);
  } else {
    stopLedSignal();
  }
}

// Handle one key from the remote. Mode keys change the mode; any other
// key goes to the remote control mode (if it is active).
void handleKey(byte command) {
  switch (command) {
    case 12:
      setMode('S', NO_LED);
      break;
    case 107:
      setMode('R', RED_LED_PIN);
      break;
    case 108:
      setMode('C', GREEN_LED_PIN);
      break;
    case 109:
      setMode('L', YELLOW_LED_PIN);
      break;
    default:
      // Ignore driving keys while the mode LED is still blinking.
      if (MODE == 'R' && !isLedSignalActive()) {
        handleRemoteControlKey(command);
      }
      break;
  }
}

void setup() {
  Serial.begin(9600);

  motorsInit();
  ledSignalInit();

  // Bumpers use the internal pull-up: they read LOW when pressed.
  pinMode(L_SIDE_SENSOR, INPUT_PULLUP);
  pinMode(R_SIDE_SENSOR, INPUT_PULLUP);

  // Unconnected analog pin 5 gives noise, which makes a different random
  // sequence on every start (used for the random rotation time).
  randomSeed(analogRead(5));
}

void loop() {
  // Read the remote exactly once per loop; read() must be polled often.
  byte toggle, address, command;
  if (rc5.read(&toggle, &address, &command)) {
    // Print the received frame (useful to find the key numbers).
    Serial.print("A:");
    Serial.print(address);
    Serial.print(" K:");
    Serial.print(command);
    Serial.print(" T:");
    Serial.println(toggle);

    handleKey(command);
  }

  // Advance the mode-change blink (if one is running).
  updateLedSignal();

  // The robot stays stopped while the mode change is being signalled.
  if (isLedSignalActive()) {
    return;
  }

  // Run the active mode. Stop mode ('S') does nothing.
  if (MODE == 'R') {
    remoteControl();
  }
  if (MODE == 'C') {
    avoidCollision();
  }
  if (MODE == 'L') {
    followLine();
  }
}
