#include <Servo.h>

Servo myServo;

const int ch1Pin = 2;     // RC Channel 1 (Servo)
const int ch2Pin = 3;     // RC Channel 2 (Motor Relays)
const int relay1 = 7;     // Relay 1 Signal
const int relay2 = 8;     // Relay 2 Signal
const int servoPin = 9;   // Servo Signal

// RC Pulse Settings (microseconds)
const int centerPulse = 1500;
const int startBand = 80; // Motor starts when stick is more than 80us from center
const int stopBand = 40;  // Motor stops when stick is back within 40us of center

// Motor smoothing
const int confirmCount = 3;                // Matching readings needed before relays switch
const unsigned long signalTimeout = 250;   // ms without a valid pulse before failsafe
const unsigned long reverseDelay = 300;    // ms the motor stays off before starting again

int motorDir = 0;      // What the relays are doing now: 1 = forward, -1 = reverse, 0 = stopped
int pendingDir = 0;    // Direction waiting to be confirmed
int pendingCount = 0;
unsigned long lastCh1 = 0;      // Time of last valid pulse
unsigned long lastCh2 = 0;
unsigned long motorStoppedAt = 0;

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
    lastCh1 = millis();
    myServo.writeMicroseconds(constrain(ch1, 1000, 2000));
  } else if (millis() - lastCh1 > signalTimeout) {
    // Failsafe: Center servo if signal is really lost (not just one bad pulse)
    myServo.writeMicroseconds(centerPulse);
  }

  // 2. Control Motor Relays (Channel 2)
  if (ch2 >= 900 && ch2 <= 2100) {
    lastCh2 = millis();
    int wanted = readDirection(ch2);

    // Only act once several readings in a row agree
    if (wanted != pendingDir) {
      pendingDir = wanted;
      pendingCount = 1;
    } else if (pendingCount < confirmCount) {
      pendingCount++;
    }
    if (pendingCount >= confirmCount) {
      setMotor(pendingDir);
    }
  } else if (millis() - lastCh2 > signalTimeout) {
    // Failsafe: Stop motor if signal is really lost
    pendingDir = 0;
    pendingCount = 0;
    setMotor(0);
  }
}

// Turn a pulse width into a direction. A running motor uses the smaller
// stopBand, so stick jitter near the threshold can't toggle the relays.
int readDirection(int pulse) {
  int offset = pulse - centerPulse;
  if (offset > (motorDir == 1 ? stopBand : startBand)) return 1;
  if (offset < -(motorDir == -1 ? stopBand : startBand)) return -1;
  return 0;
}

// Switch relays only on a change, always pausing before a restart or reversal
void setMotor(int dir) {
  if (dir == motorDir) return;

  if (motorDir != 0) {
    stopMotor();
    motorDir = 0;
    motorStoppedAt = millis();
    return;
  }

  if (millis() - motorStoppedAt < reverseDelay) return;
  if (dir == 1) motorForward();
  else motorReverse();
  motorDir = dir;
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
