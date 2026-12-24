#include <Servo.h>

Servo myServo;

const int ch1Pin = 2;     // RC Channel 1 (Servo)
const int ch2Pin = 3;     // RC Channel 2 (Motor Relays)
const int relay1 = 7;     // Relay 1 Signal
const int relay2 = 8;     // Relay 2 Signal
const int servoPin = 9;   // Servo Signal

// RC Pulse Settings (microseconds)
const int centerPulse = 1500;
const int deadband = 50;  // +/- 50us deadband (1450 to 1550 stops motor)

void setup() {
  pinMode(ch1Pin, INPUT);
  pinMode(ch2Pin, INPUT);
  pinMode(relay1, OUTPUT);
  pinMode(relay2, OUTPUT);

  // Start with motor stopped (HIGH = OFF for Active-LOW relays)
  stopMotor();

  // Attach and center the servo
  myServo.attach(servoPin);
  myServo.writeMicroseconds(centerPulse);
}

void loop() {
  // Read RC pulse widths (timeout after 30,000 us / 30ms)
  int ch1 = pulseIn(ch1Pin, HIGH, 30000);
  int ch2 = pulseIn(ch2Pin, HIGH, 30000);

  // 1. Control Servo (Channel 1)
  if (ch1 >= 900 && ch1 <= 2100) {
    // Pass the pulse directly to the servo for smooth, full resolution
    myServo.writeMicroseconds(constrain(ch1, 1000, 2000));
  } else {
    // Failsafe: Center servo if signal is lost
    myServo.writeMicroseconds(centerPulse);
  }

  // 2. Control Motor Relays (Channel 2)
  if (ch2 >= 900 && ch2 <= 2100) {
    if (ch2 > centerPulse + deadband) {
      motorForward();
    } else if (ch2 < centerPulse - deadband) {
      motorReverse();
    } else {
      stopMotor(); // Stick is inside the 1450–1550 us deadband
    }
  } else {
    // Failsafe: Stop motor if signal is lost
    stopMotor();
  }
}

// Helper Functions (Assuming Active-LOW relays)
void motorForward() {
  digitalWrite(relay1, LOW);
  digitalWrite(relay2, HIGH);
}

void motorReverse() {
  digitalWrite(relay1, HIGH);
  digitalWrite(relay2, LOW);
}

void stopMotor() {
  digitalWrite(relay1, HIGH);
  digitalWrite(relay2, HIGH);
}
