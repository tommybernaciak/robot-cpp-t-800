#include <Arduino.h>
#include <RC5.h>

#define L_PWM 5
#define L_DIR 4
#define R_PWM 6
#define R_DIR 9
#define DIR_FORWARD 0
#define DIR_BACKWARD 1
#define PWM_MAX 165
#define L_SIDE_SENSOR A2
#define R_SIDE_SENSOR A3
#define R_LIGHT_SENSOR A0
#define L_LIGHT_SENSOR A1
#define IN_LINE_BORDER_VALUE 900
#define RC_PIN 3
#define RED_LED_PIN 12
#define GREEN_LED_PIN 8
#define YELLOW_LED_PIN 7
#define NO_LED -1

// LED mode signal: ON/OFF/ON/OFF/ON/OFF, 300 ms each step (1.5 s in total)
#define LED_BLINK_STEP_MS 300
#define LED_BLINK_TOGGLES 5

// Duration of timed moves in remote control mode
#define RC_MOVE_MS 500

RC5 rc5(RC_PIN);
char MODE = 'S';
// S - Stop
// R - remote control
// C - collision
// L - line follower

// ---- Non-blocking state ----

// LED mode signal
int blinkPin = NO_LED;
byte blinkStep = 0;
unsigned long blinkStepStart = 0;

// Collision avoidance maneuver
enum CollisionState {
  CS_DRIVE,
  CS_STOP_BEFORE_BACK,
  CS_BACK,
  CS_STOP_BEFORE_ROTATE,
  CS_ROTATE
};
CollisionState collisionState = CS_DRIVE;
unsigned long collisionStepStart = 0;
unsigned long collisionRotateMs = 0;
char collisionRotateDir = 'R';

// Remote control timed move
bool rcMoveTimed = false;
unsigned long rcMoveStart = 0;

// ---- Motors ----

void runMotor(int dir, int velocityPercent) {
  int V = map(abs(velocityPercent), 0, 100, 0, PWM_MAX);
  // direction
  if (velocityPercent > 0) {
    digitalWrite(dir, DIR_FORWARD);
  } else {
    digitalWrite(dir, DIR_BACKWARD);
  }
  // velocity
  if (dir == L_DIR) {
     analogWrite(L_PWM, V);
  }
  if (dir == R_DIR) {
     analogWrite(R_PWM, V);
  }
}

void run(int velocityPercent) {
  runMotor(L_DIR, velocityPercent);
  runMotor(R_DIR, velocityPercent);
}

void stop() {
  analogWrite(L_PWM, 0);
  analogWrite(R_PWM, 0);
}

void turn(char dir, int velocityPercent) {
  int v = abs(velocityPercent);
  if (dir == 'L') {
    runMotor(L_DIR, v/4);
    runMotor(R_DIR, v);
  }
  if (dir == 'R') {
    runMotor(L_DIR, v);
    runMotor(R_DIR, v/4);
  }
}

void rotate(char dir, int velocityPercent) {
  int v = abs(velocityPercent);
  if (dir == 'L') {
    runMotor(L_DIR, -v);
    runMotor(R_DIR, v);
  }
  if (dir == 'R') {
    runMotor(L_DIR, v);
    runMotor(R_DIR, -v);
  }
}

// ---- LED mode signal (non-blocking) ----

void stopLedSignal() {
  if (blinkPin != NO_LED) {
    digitalWrite(blinkPin, LOW);
  }
  blinkPin = NO_LED;
}

void startLedSignal(int pin) {
  stopLedSignal();
  blinkPin = pin;
  blinkStep = 0;
  blinkStepStart = millis();
  digitalWrite(pin, HIGH);
}

bool isLedSignalActive() {
  return blinkPin != NO_LED;
}

void updateLedSignal() {
  if (!isLedSignalActive() || millis() - blinkStepStart < LED_BLINK_STEP_MS) {
    return;
  }
  blinkStepStart += LED_BLINK_STEP_MS;
  blinkStep++;
  digitalWrite(blinkPin, (blinkStep % 2 == 0) ? HIGH : LOW);
  if (blinkStep >= LED_BLINK_TOGGLES) {
    blinkPin = NO_LED;  // finished, LED is already LOW
  }
}

// ---- Line follower ----

boolean isInLine(int sensor) {
  if (analogRead(sensor) > IN_LINE_BORDER_VALUE) {
    return 1;
  } else {
    return 0;
  }
}

void followLine() {
  if (isInLine(L_LIGHT_SENSOR) && isInLine(R_LIGHT_SENSOR)) {
    run(25);
  } else if (!isInLine(R_LIGHT_SENSOR)) {
    turn('L', 15);
  } else if (!isInLine(L_LIGHT_SENSOR)) {
    turn('R', 15);
  }
}

// ---- Collision avoidance (non-blocking state machine) ----

void setCollisionState(CollisionState state) {
  collisionState = state;
  collisionStepStart = millis();
}

void avoidCollision() {
  unsigned long elapsed = millis() - collisionStepStart;

  switch (collisionState) {
    case CS_DRIVE: {
      bool leftHit = digitalRead(L_SIDE_SENSOR) == LOW;
      bool rightHit = digitalRead(R_SIDE_SENSOR) == LOW;
      if (leftHit || rightHit) {
        // Turn away from the side that was hit
        collisionRotateDir = leftHit ? 'R' : 'L';
        collisionRotateMs = 200 + random(1, 20) * 10;
        stop();
        setCollisionState(CS_STOP_BEFORE_BACK);
      } else {
        run(50);
      }
      break;
    }
    case CS_STOP_BEFORE_BACK:
      if (elapsed >= 200) {
        run(-20);
        setCollisionState(CS_BACK);
      }
      break;
    case CS_BACK:
      if (elapsed >= 1000) {
        stop();
        setCollisionState(CS_STOP_BEFORE_ROTATE);
      }
      break;
    case CS_STOP_BEFORE_ROTATE:
      if (elapsed >= 200) {
        rotate(collisionRotateDir, 30);
        setCollisionState(CS_ROTATE);
      }
      break;
    case CS_ROTATE:
      if (elapsed >= collisionRotateMs) {
        setCollisionState(CS_DRIVE);
      }
      break;
  }
}

// ---- Remote control ----

void startTimedMove() {
  rcMoveTimed = true;
  rcMoveStart = millis();
}

void handleRemoteControlKey(byte command) {
  switch(command) {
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
    case 87:
      stop();
      rcMoveTimed = false;
      break;
  }
}

void remoteControl() {
  if (rcMoveTimed && millis() - rcMoveStart >= RC_MOVE_MS) {
    stop();
    rcMoveTimed = false;
  }
}

// ---- Mode handling ----

void setMode(char newMode, int ledPin) {
  // Ignore repeated frames of a held mode key
  if (newMode == MODE) {
    return;
  }
  stop();
  MODE = newMode;
  rcMoveTimed = false;
  setCollisionState(CS_DRIVE);
  if (ledPin != NO_LED) {
    startLedSignal(ledPin);
  } else {
    stopLedSignal();
  }
}

void handleKey(byte command) {
  switch(command) {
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
      if (MODE == 'R' && !isLedSignalActive()) {
        handleRemoteControlKey(command);
      }
      break;
  }
}

void setup() {
  Serial.begin(9600);

  pinMode(L_DIR, OUTPUT);
  pinMode(R_DIR, OUTPUT);
  pinMode(L_PWM, OUTPUT);
  pinMode(R_PWM, OUTPUT);
  pinMode(L_SIDE_SENSOR, INPUT_PULLUP);
  pinMode(R_SIDE_SENSOR, INPUT_PULLUP);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(YELLOW_LED_PIN, OUTPUT);

  randomSeed(analogRead(5));
}

void loop() {
  // Read the remote exactly once per loop; read() must be polled often.
  byte toggle, address, command;
  if (rc5.read(&toggle, &address, &command)) {
    Serial.print("A:");
    Serial.print(address);
    Serial.print(" K:");
    Serial.print(command);
    Serial.print(" T:");
    Serial.println(toggle);

    handleKey(command);
  }

  updateLedSignal();

  // The robot stays stopped while the mode change is being signalled
  if (isLedSignalActive()) {
    return;
  }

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
