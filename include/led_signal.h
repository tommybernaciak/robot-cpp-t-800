/*
 * led_signal.h
 *
 * Non-blocking LED blink used to signal a mode change.
 * "Non-blocking" means nothing here uses delay(): startLedSignal() only
 * records the start time, and updateLedSignal() (called on every pass of
 * loop()) toggles the LED when it is time. This keeps the IR remote
 * decoder polled while the LED blinks.
 */
#pragma once

#include <Arduino.h>

// Value meaning "no LED is blinking".
#define NO_LED -1

// Start the blink sequence on `pin` (ON/OFF/ON/OFF/ON, 1.5 s in total).
// Any blink already in progress is stopped first.
void startLedSignal(int pin);

// Stop the blink immediately and switch the LED off.
void stopLedSignal();

// True while a blink sequence is running.
bool isLedSignalActive();

// Advance the blink sequence. Call on every loop() pass.
void updateLedSignal();

// Configure the three mode LED pins as outputs. Call once from setup().
void ledSignalInit();
