/*
 * led_signal.cpp
 *
 * Implementation of the non-blocking mode-change LED blink.
 */
#include "led_signal.h"
#include "config.h"

// Each step of the sequence lasts 300 ms.
#define LED_BLINK_STEP_MS 300
// The LED starts ON (step 0) and then toggles 5 times:
//   ON(0) -> OFF(1) -> ON(2) -> OFF(3) -> ON(4) -> OFF(5, end)
// That is 5 intervals of 300 ms = 1.5 s in total.
#define LED_BLINK_TOGGLES 5

// State of the blink in progress (private to this file).
static int blinkPin = NO_LED;            // LED being blinked, or NO_LED
static byte blinkStep = 0;               // current step: even = ON, odd = OFF
static unsigned long blinkStepStart = 0; // when the current step began (ms)

void ledSignalInit() {
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(YELLOW_LED_PIN, OUTPUT);
}

void stopLedSignal() {
  // Make sure the LED is not left on when we cancel a blink.
  if (blinkPin != NO_LED) {
    digitalWrite(blinkPin, LOW);
  }
  blinkPin = NO_LED;
}

void startLedSignal(int pin) {
  stopLedSignal();               // cancel any previous blink
  blinkPin = pin;
  blinkStep = 0;
  blinkStepStart = millis();
  digitalWrite(pin, HIGH);       // step 0 = LED ON
}

bool isLedSignalActive() {
  return blinkPin != NO_LED;
}

void updateLedSignal() {
  // Nothing to do if no blink is running or the current step is not over.
  // Subtracting millis() values stays correct when millis() wraps around.
  if (!isLedSignalActive() || millis() - blinkStepStart < LED_BLINK_STEP_MS) {
    return;
  }

  // Move to the next step. Adding the step length (instead of reading
  // millis() again) keeps the timing from drifting.
  blinkStepStart += LED_BLINK_STEP_MS;
  blinkStep++;

  // Even steps = ON, odd steps = OFF.
  digitalWrite(blinkPin, (blinkStep % 2 == 0) ? HIGH : LOW);

  if (blinkStep >= LED_BLINK_TOGGLES) {
    blinkPin = NO_LED;  // finished; the LED is already LOW
  }
}
