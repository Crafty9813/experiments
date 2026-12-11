#include <Servo.h>

Servo thumb;
Servo indexFinger;
Servo middleFinger;
Servo ringFinger;
Servo pinkyFinger;

const int OPEN_ANGLE = 0;
const int CLOSED_ANGLE = 135;

void setup() {
  thumb.attach(3);
  indexFinger.attach(5);
  middleFinger.attach(6);
  ringFinger.attach(9);
  pinkyFinger.attach(10);

  openHand();
  delay(1000);
}

void loop() {
  closeHand();
  delay(1500);

  openHand();
  delay(1500);

  pointGesture();
  delay(1500);

  yGesture();
  delay(1500);

  openHand();
  delay(1500);
}

void moveFingers(int angle) {
  angle = constrain(angle, 0, 180);
  thumb.write(angle);
  indexFinger.write(angle);
  middleFinger.write(angle);
  ringFinger.write(angle);
  pinkyFinger.write(angle);
}

void openHand() {
  moveFingers(OPEN_ANGLE);
}

void closeHand() {
  moveFingers(CLOSED_ANGLE);
}

void pointGesture() {
  thumb.write(CLOSED_ANGLE);
  indexFinger.write(OPEN_ANGLE);
  middleFinger.write(CLOSED_ANGLE);
  ringFinger.write(CLOSED_ANGLE);
  pinkyFinger.write(CLOSED_ANGLE);
}

void yGesture() {
  thumb.write(CLOSED_ANGLE);
  indexFinger.write(OPEN_ANGLE);
  middleFinger.write(OPEN_ANGLE);
  ringFinger.write(CLOSED_ANGLE);
  pinkyFinger.write(CLOSED_ANGLE);
}
