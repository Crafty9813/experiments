// Caterpillar robot that plays music

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <AccelStepper.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27, 20, 4);

const int potPin = A0;
const int buttonPin = 3;
const int buzzerPin = 12;

unsigned long lastMenuUpdate = 0;
const unsigned long menuUpdateInterval = 100;

#define M1_IN1 8
#define M1_IN2 9
#define M1_IN3 10
#define M1_IN4 11

AccelStepper motor1(
  AccelStepper::HALF4WIRE,
  M1_IN1, M1_IN3, M1_IN2, M1_IN4
);

#define M2_IN1 4
#define M2_IN2 5
#define M2_IN3 6
#define M2_IN4 7

AccelStepper motor2(
  AccelStepper::HALF4WIRE,
  M2_IN1, M2_IN3, M2_IN2, M2_IN4
);

// Servo motors
Servo servo1;
Servo servo2;
Servo servo3;
Servo servo4;

const int servoPin1 = 13;
const int servoPin2 = 32;
const int servoPin3 = 33;
const int servoPin4 = 34;

// Servo positions
const int SERVO_HOME = 0;
const int SERVO_OFFSET = 30;

const int barPins[10] = {
  22, 23, 24, 25, 26,
  27, 28, 29, 30, 31
};

const long maxSteps = 2048;

int motorSequence = 0;

void setupServos() {
  servo1.attach(servoPin1);
  servo2.attach(servoPin2);
  servo3.attach(servoPin3);
  servo4.attach(servoPin4);

  // Initial positions
  servo1.write(0);
  servo2.write(0);

  servo3.write(30);
  servo4.write(30);
}

void setupMotors() {

  for (int i = 0; i < 10; i++) {
    pinMode(barPins[i], OUTPUT);
    digitalWrite(barPins[i], LOW);
  }

  motor1.setMaxSpeed(600);
  motor1.setAcceleration(400);

  motor2.setMaxSpeed(600);
  motor2.setAcceleration(400);

  motor1.setCurrentPosition(0);
  motor2.setCurrentPosition(0);

  // Motor 1 forward, motor 2 backward
  motor1.moveTo(maxSteps);
  motor2.moveTo(-maxSteps);
}

const char* menuItems[] = {
  "1. Happy Birthday",
  "2. Merry Christmas",
  "3. Jingle Bells",
  "4. Rickroll",
  "5. Sasageyo",
  "6. Minecraft Sweden"
};

const int totalItems = 6;
const int visibleRows = 4;

int currentSelection = 0;
int lastSelection = -1;
int topItemIndex = 0;

#define REST 0
#define AS3 233
#define D3 147
#define G3 196
#define B3 247
#define C4 262
#define CS4 277
#define D4 294
#define DS4 311
#define E4 330
#define F4 349
#define FS4 370
#define G4 392
#define GS4 415
#define A4 440
#define AS4 466
#define B4 494
#define C5 523
#define CS5 554
#define D5 587
#define DS5 622
#define E5 659
#define F5 698
#define FS5 740
#define G5 784
#define GS5 831
#define A5 880
#define AS5 932
#define B5 988

int birthday[] = {
  G4, G4, A4, G4, C5, B4,
  G4, G4, A4, G4, D5, C5,
  G4, G4, G5, E5, C5, B4, A4,
  F5, F5, E5, C5, D5, C5
};

int birthdayDur[] = {
  250, 250, 500, 500, 500, 1000,
  250, 250, 500, 500, 500, 1000,
  250, 250, 500, 500, 500, 500, 1000,
  250, 250, 500, 500, 500, 1000
};

int christmas[] = {
  C4,
  F4, F4, G4, F4, E4,
  D4, D4, D4,
  G4, G4, A4, G4, F4,
  E4, C4, C4,
  A4, A4, AS4, A4, G4,
  F4, D4, C4, C4,
  D4, G4, E4, F4
};

int christmasDur[] = {
  400,
  400, 200, 200, 200, 200,
  400, 400, 400,
  400, 200, 200, 200, 200,
  400, 400, 400,
  400, 200, 200, 200, 200,
  400, 400, 200, 200,
  400, 400, 400, 800
};

int jingle[] = {
  E4, E4, E4,
  E4, E4, E4,
  E4, G4, C4, D4, E4,
  F4, F4, F4, F4,
  F4, E4, E4, E4, E4,
  E4, D4, D4, E4, D4, G4
};

int jingleDur[] = {
  250, 250, 500,
  250, 250, 500,
  250, 250, 350, 150, 800,
  250, 250, 350, 150,
  250, 250, 250, 125, 125,
  250, 250, 250, 250, 500, 500
};

int rickroll[] = {
  CS4, DS4, FS4, DS4, AS4, AS4, GS4,
  CS4, DS4, FS4, DS4, GS4, GS4, FS4, F4, DS4,
  CS4, DS4, FS4, DS4, FS4, GS4, F4, DS4, CS4, CS4, GS4, FS4,
  REST,
  CS4, DS4, FS4, DS4, AS4, AS4, GS4,
  CS4, DS4, FS4, DS4, CS5, F4, FS4, F4, DS4,
  CS4, DS4, FS4, DS4, FS4, GS4, F4, DS4, CS4, CS4, GS4, FS4
};

int rickrollDur[] = {
  150, 150, 150, 150, 450, 450, 900,
  150, 150, 150, 150, 450, 450, 450, 150, 300,
  150, 150, 150, 150, 600, 300, 450, 150, 600, 300, 600, 1000,
  200,
  150, 150, 150, 150, 450, 450, 900,
  150, 150, 150, 150, 600, 300, 450, 150, 300,
  150, 150, 150, 150, 600, 300, 450, 150, 600, 300, 600, 1000
};

int sasageyo[] = {
  DS4, DS4, GS4, G4,
  REST,
  DS4, DS4, F4, DS4, C4, AS3,
  REST,
  DS4, DS4, F4, F4, GS4, GS4, G4, G4, G4,
  REST,
  DS4, DS4, F4, F4, F4, DS4, C4, AS3, C4, DS4, F4, GS4, G4, F4, DS4
};

int sasageyoDur[] = {
  160, 160, 320, 480,
  140,
  160, 160, 260, 160, 160, 480,
  140,
  160, 160, 260, 160, 260, 160, 220, 220, 520,
  180,
  160, 160, 220, 160, 160, 160, 160, 160, 220, 160, 160, 240, 240, 240, 600
};

int minecraft[] = {
  G3, D4, A4, E4, B4,
  FS4, CS5, E4, B4,
  G3, D4, A4, E4, B4,
  FS4, CS5, A4, FS4, E4, D4
};

int minecraftDur[] = {
  900, 900, 900, 900, 1600,
  900, 1400, 900, 1600,
  900, 900, 900, 900, 1600,
  900, 1200, 700, 700, 700, 1800
};

void updateMotors() {
  motor1.run();
  motor2.run();

  if (motor1.distanceToGo() == 0 && motor2.distanceToGo() == 0) {
    if (motorSequence == 0) {
      // Steppers reached max pos
      updateServos(0);

      // Reverse stepper direction
      motor1.moveTo(0);
      motor2.moveTo(0);

      motorSequence = 1;
    } else {
      // Steppers returned to starting position
      updateServos(1);

      // Repeat jiggle
      motor1.moveTo(maxSteps);
      motor2.moveTo(-maxSteps);

      motorSequence = 0;
    }
  }

  updateLEDBar();
}

void updateServos(int sequence) {
  if (sequence == 0) {
    // First pair moves to 30 degrees
    servo1.write(30);
    servo2.write(30);

    // Second pair returns to 0 degrees
    servo3.write(0);
    servo4.write(0);
  }
  else {
    // First pair returns to 0 degrees
    servo1.write(0);
    servo2.write(0);

    // Second pair moves to 30 degrees
    servo3.write(30);
    servo4.write(30);
  }
}

void updateLEDBar() {
  long currentPosition = motor1.currentPosition();

  int barsToLight = map(
    currentPosition,
    0,
    maxSteps,
    0,
    10
  );

  barsToLight = constrain(barsToLight, 0, 10);

  for (int i = 0; i < 10; i++) {
    digitalWrite(
      barPins[i],
      (i < barsToLight) ? HIGH : LOW
    );
  }
}

void motorFriendlyDelay(unsigned long duration) {
  unsigned long startTime = millis();

  while (millis() - startTime < duration) {
    updateMotors();
  }
}

void setup() {
  lcd.init();
  Wire.setClock(400000);
  lcd.backlight();

  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);

  setupMotors();
  setupServos();

  lcd.setCursor(2, 1);
  lcd.print("beat box!");

  lcd.setCursor(4, 2);
  lcd.print("by Jonathan Li");

  motorFriendlyDelay(2000);

  updateMenu();
}

void loop() {
  // Keep motors moving continuously
  updateMotors();

  int potValue = analogRead(potPin);

  int newSelection = map(
      potValue, 0, 1023, 0, totalItems
  );

  newSelection = constrain(
      newSelection, 0, totalItems - 1
  );

  if (newSelection != currentSelection) {
      currentSelection = newSelection;
  }

  if (currentSelection != lastSelection &&
      millis() - lastMenuUpdate >= menuUpdateInterval) {

      updateMenu();

      lastSelection = currentSelection;
      lastMenuUpdate = millis();
  }

  /*
  int potValue = analogRead(potPin);

  currentSelection = map(
    potValue, 0, 1023, 0, totalItems
  );

  currentSelection = constrain(
    currentSelection, 0, totalItems - 1
  );

  if (currentSelection != lastSelection) {
    updateMenu();
    lastSelection = currentSelection;
  }*/

  if (digitalRead(buttonPin) == LOW) {
    motorFriendlyDelay(50);

    if (digitalRead(buttonPin) == LOW) {
      executeAction(currentSelection);

      while (digitalRead(buttonPin) == LOW) {
        updateMotors();
      }

      motorFriendlyDelay(200);

      updateMenu();
      lastSelection = currentSelection;
    }
  }
}

void updateMenu() {
  if (currentSelection < topItemIndex) {
    topItemIndex = currentSelection;
  }
  else if (currentSelection >= topItemIndex + visibleRows) {
    topItemIndex = currentSelection - visibleRows + 1;
  }

  //lcd.clear();
  // NEW clearing
  for (int row = 0; row < visibleRows; row++) {
    lcd.setCursor(0, row);
    lcd.print("                    ");
  }

  for (int row = 0; row < visibleRows; row++) {
    int itemIndex = topItemIndex + row;
    if (itemIndex >= totalItems) break;

    lcd.setCursor(0, row);

    lcd.print(
      itemIndex == currentSelection ? ">" : " "
    );

    lcd.print(menuItems[itemIndex]);
  }
}

void playMelody(int melody[], int durations[], int length) {
  lcd.setCursor(0, 2);
  lcd.print("Playing...          ");

  for (int i = 0; i < length; i++) {
    if (melody[i] == REST) {
      noTone(buzzerPin);
      motorFriendlyDelay(durations[i]);
    }
    else {
      tone(buzzerPin, melody[i]);
      motorFriendlyDelay(durations[i]);
      noTone(buzzerPin);
    }

    motorFriendlyDelay(40);
  }

  noTone(buzzerPin);
}

void executeAction(int index) {
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Now Playing:");

  lcd.setCursor(0, 1);
  lcd.print(menuItems[index]);

  lcd.setCursor(0, 3);
  lcd.print("Enjoy the music!");

  switch (index) {
    case 0:
      playMelody(
        birthday,
        birthdayDur,
        sizeof(birthday) / sizeof(birthday[0])
      );
      break;

    case 1:
      playMelody(
        christmas,
        christmasDur,
        sizeof(christmas) / sizeof(christmas[0])
      );
      break;

    case 2:
      playMelody(
        jingle,
        jingleDur,
        sizeof(jingle) / sizeof(jingle[0])
      );
      break;

    case 3:
      playMelody(
        rickroll,
        rickrollDur,
        sizeof(rickroll) / sizeof(rickroll[0])
      );
      break;

    case 4:
      playMelody(
        sasageyo,
        sasageyoDur,
        sizeof(sasageyo) / sizeof(sasageyo[0])
      );
      break;

    case 5:
      playMelody(
        minecraft,
        minecraftDur,
        sizeof(minecraft) / sizeof(minecraft[0])
      );

      break;
  }

  noTone(buzzerPin);
  lcd.clear();
  lcd.setCursor(3, 1);
  lcd.print("Song Finished!");

  motorFriendlyDelay(1500);
}
