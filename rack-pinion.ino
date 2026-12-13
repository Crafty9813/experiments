// Moves a stepper motor with a potentiometer and updates an LED bar graph to show the motor position.
// I used this for a rack and pinion mechanism.
#include <AccelStepper.h>

const int potPin = A0;

// ULN2003
#define IN1 8
#define IN2 9
#define IN3 10
#define IN4 11

AccelStepper stepper(
  AccelStepper::HALF4WIRE,
  IN1, IN3, IN2, IN4
);

// LED bar
const int barPins[10] = {
  22, 23, 24, 25, 26,
  27, 28, 29, 30, 31
};

const long maxSteps = 3500;

float filteredPot = 0;

unsigned long lastPotRead = 0;
const unsigned long potInterval = 10;

// Motor target
long targetPosition = 0;

void setup() {
  // Initialize LEDs
  for (int i = 0; i < 10; i++) {
    pinMode(barPins[i], OUTPUT);
    digitalWrite(barPins[i], LOW);
  }

  stepper.setMaxSpeed(2000);
  stepper.setAcceleration(2000);

  filteredPot = analogRead(potPin);

}

void loop() {
  // Read pot
  if (millis() - lastPotRead >= potInterval) {
    lastPotRead = millis();
    int rawValue = analogRead(potPin);

    // Smooth pot readings w/ complementary filter
    filteredPot = (filteredPot * 0.75) + (rawValue * 0.25);

    targetPosition = map(
      (int)filteredPot,
      0, 1023,
      0, maxSteps
    );

    stepper.moveTo(targetPosition);
  }

  stepper.run();

  long currentPosition = stepper.currentPosition();

  // Convert motor pos to LED pos
  int barsToLight = map(
    currentPosition,
    0, maxSteps,
    0, 10
  );

  barsToLight = constrain(barsToLight, 0, 10);

  // Update LED bar graph
  for (int i = 0; i < 10; i++) {
    digitalWrite(
      barPins[i],
      (i < barsToLight) ? HIGH : LOW
    );

  }

}
