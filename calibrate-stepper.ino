// Just for moving a single stepper to test directions or calibrate.

#include <AccelStepper.h>

#define IN1 4
#define IN2 5
#define IN3 6
#define IN4 7

AccelStepper stepper(
  AccelStepper::HALF4WIRE,
  IN1, IN3, IN2, IN4
);

const long stepsPerRotation = 100;

void setup() {
  stepper.setMaxSpeed(600);
  stepper.setAcceleration(300);

  stepper.moveTo(stepsPerRotation * 2);

}

void loop() {
  stepper.run();

}
