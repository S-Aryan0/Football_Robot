#define CUSTOM_SETTINGS
#define INCLUDE_GAMEPAD_MODULE

//motor forward backward pins
#define ML_IN1 33
#define ML_IN2 32
#define MR_IN1 12
#define MR_IN2 14

//pwm left right pins (enable)
#define ML_PWM 25
#define MR_PWM 26
 
#include <DabbleESP32.h>
#include <Arduino.h>

// Variable to store the previous speed
int prevSpeed = 0;

void setup() {
  // Serial begin
  Serial.begin(115200);
  //initialize dabble and set Bluetooth Name
  Dabble.begin("Dev13");

  pinMode(ML_IN1, OUTPUT);
  pinMode(ML_IN2, OUTPUT);
  pinMode(MR_IN1, OUTPUT);
  pinMode(MR_IN2, OUTPUT);

  pinMode(ML_PWM, OUTPUT);
  pinMode(MR_PWM, OUTPUT);
}

void loop() {
  Dabble.processInput();

  double y = GamePad.getYaxisData();

  double scaling_factor = 255.0 / 15.0;

  y *= scaling_factor;

  move_in_direction(y);

  turn_left();
  turn_right();
}

void move_in_direction(int y) {

  double valy = y;
  double val = abs(valy);

  if (val > 255) {
    double conv_factor = val / 255.0;
    valy /= conv_factor;
  }

  // Check if the speed is changing from 0 to a non-zero value
  if (prevSpeed == 0 && valy != 0) {
    // Gradually increase speed using a for loop
    if (valy > 0) {
      for (int i = 0; i <= valy; i++) {
        setMotor(ML_IN1, ML_IN2, ML_PWM, i);  // left motor
        setMotor(MR_IN1, MR_IN2, MR_PWM, i);  // right motor
        delay(10);  // Add small delay to smooth the transition
      }
    } else {
      for (int i = 0; i >= valy; i--) {
        setMotor(ML_IN1, ML_IN2, ML_PWM, i);  // left motor
        setMotor(MR_IN1, MR_IN2, MR_PWM, i);  // right motor
        delay(10);  // Add small delay to smooth the transition
      }
    }
  }

  // Continue moving with the specified y value
  setMotor(ML_IN1, ML_IN2, ML_PWM, valy);  //left motor
  setMotor(MR_IN1, MR_IN2, MR_PWM, valy);  //right motor

  // Store the current speed as the previous speed
  prevSpeed = valy;
}

// to set motor direction and speed using PWM
void setMotor(int in1, int in2, int pwmChannel, int speed) {
  speed = constrain(speed, -255, 255);
  int pwmSpeed = abs(speed);

  if (speed > 0) {  // forward direction
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
  } else if (speed < 0) {  // backward direction
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
  } else {  // off
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
  }

  /* set pwm speed */
  analogWrite(pwmChannel, pwmSpeed);
}

void stopMotors() {
  setMotor(ML_IN1, ML_IN2, ML_PWM, 0);
  setMotor(MR_IN1, MR_IN2, MR_PWM, 0);
}

void turn_right() {
  if (GamePad.isCirclePressed()) {
    stopMotors();

    digitalWrite(ML_IN1, LOW);
    digitalWrite(ML_IN2, HIGH);
    //analogWrite(ML_PWM, 255);
    
    digitalWrite(MR_IN1, HIGH);
    digitalWrite(MR_IN2, LOW);
    //analogWrite(MR_PWM, 255);

    delay(50);
  }
}

void turn_left() {
  if (GamePad.isSquarePressed()) {
    stopMotors();

    digitalWrite(ML_IN1, HIGH);
    digitalWrite(ML_IN2, LOW);
    //analogWrite(ML_PWM, 255);

    digitalWrite(MR_IN1, LOW);
    digitalWrite(MR_IN2, HIGH);
    //analogWrite(MR_PWM, 255);

    delay(50);
    
  }
}