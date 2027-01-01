/*
 * Football robot
 *
 * ESP32 + two-channel motor driver, driven from a phone with the Dabble gamepad
 *
 *   Joystick up / down   drive forward / backward
 *   Square, Circle       spin on the spot
 *
 * The robot ramps up when it pulls away, for a smooth start.
 */

#define CUSTOM_SETTINGS
#define INCLUDE_GAMEPAD_MODULE
#include <DabbleESP32.h>
#include <Arduino.h>

// ---------------------------------------------------------------- settings

const char BLUETOOTH_NAME[] = "Dev13";

struct Motor {
  uint8_t power;     // PWM pin, sets the speed
  uint8_t forward;
  uint8_t backward;
};

const Motor LEFT_MOTOR  = {25, 33, 32};
const Motor RIGHT_MOTOR = {26, 12, 14};

// Speeds are 0 to 255. Raise TOP_SPEED for a faster robot.
const int TOP_SPEED = 119;
const int TURN_SPEED = 119;

const float STICK_MAX = 7.0;             // Dabble reports the joystick as -7 to 7
const unsigned long RAMP_STEP_MS = 10;   // pulling away: one more unit of speed every 10 ms

// ---------------------------------------------------------------- setup and main loop

void setup() {
  setUpMotor(LEFT_MOTOR);
  setUpMotor(RIGHT_MOTOR);
  drive(0, 0);

  Serial.begin(115200);
  Dabble.begin(BLUETOOTH_NAME);
}

void loop() {
  Dabble.processInput();

  if (GamePad.isSquarePressed()) {
    rampTo(0);
    drive(TURN_SPEED, -TURN_SPEED);
  } else if (GamePad.isCirclePressed()) {
    rampTo(0);
    drive(-TURN_SPEED, TURN_SPEED);
  } else {
    int wanted = GamePad.getYaxisData() * TOP_SPEED / STICK_MAX;
    int speed = rampTo(wanted);
    drive(speed, speed);
  }
}

// ---------------------------------------------------------------- driving

// Ramps up from a standstill, then follows the joystick directly.
// It never waits, so letting go of the stick stops the robot at once, even halfway up.
int rampTo(int wanted) {
  static int speed = 0;
  static bool ramping = false;
  static unsigned long lastStep = 0;

  bool changedDirection = (wanted > 0 && speed < 0) || (wanted < 0 && speed > 0);
  if (wanted == 0 || (ramping && changedDirection)) speed = 0;
  if (wanted == 0) {
    ramping = false;
    return 0;
  }

  if (speed == 0 && !ramping) {
    ramping = true;
    lastStep = millis();
  }
  if (!ramping) {
    speed = wanted;
    return speed;
  }

  while (millis() - lastStep >= RAMP_STEP_MS && abs(speed) < abs(wanted)) {
    speed += wanted > 0 ? 1 : -1;
    lastStep += RAMP_STEP_MS;
  }
  if (abs(speed) >= abs(wanted)) {
    speed = wanted;
    ramping = false;
  }
  return speed;
}

// ---------------------------------------------------------------- hardware

// Speeds run from -255 (full backward) to 255 (full forward).
void drive(int left, int right) {
  setMotor(LEFT_MOTOR, left);
  setMotor(RIGHT_MOTOR, right);
}

void setUpMotor(const Motor &motor) {
  pinMode(motor.power, OUTPUT);
  pinMode(motor.forward, OUTPUT);
  pinMode(motor.backward, OUTPUT);
}

void setMotor(const Motor &motor, int speed) {
  speed = constrain(speed, -255, 255);
  digitalWrite(motor.forward, speed > 0 ? HIGH : LOW);
  digitalWrite(motor.backward, speed < 0 ? HIGH : LOW);
  analogWrite(motor.power, abs(speed));
}
