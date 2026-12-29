// A smoke detector using the MQ-2 gas sensor

const int gasSensorPin = A0;
const int buzzerPin = 8;

// Adjust after testing in clean air (usually 300–500)
int dangerThreshold = 400;

void setup() {
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int gasLevel = analogRead(gasSensorPin);
  
  Serial.print("Gas reading: ");
  Serial.println(gasLevel);

  if (gasLevel > dangerThreshold) {
    // Danger detected: alternating alarm tone
    tone(buzzerPin, 1000); // 1000 Hz tone
    delay(250);
    tone(buzzerPin, 1500); // 1500 Hz tone
    delay(250);
  } else {
    // Safe: turn off buzzer
    noTone(buzzerPin);
    delay(500);
  }
}
