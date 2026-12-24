const int relay1 = 7;
const int relay2 = 8;

void setup() {
  pinMode(relay1, OUTPUT);
  pinMode(relay2, OUTPUT);
  
  // Start with both relays OFF (HIGH for Active-LOW modules)
  digitalWrite(relay1, HIGH);
  digitalWrite(relay2, HIGH);
}

void loop() {
  // Spin Forward for 2 seconds
  digitalWrite(relay1, LOW);
  digitalWrite(relay2, HIGH);
  delay(2000);

  // Stop for 1 second (Always pause briefly before reversing!)
  digitalWrite(relay1, HIGH);
  digitalWrite(relay2, HIGH);
  delay(1000);

  // Spin Reverse for 2 seconds
  digitalWrite(relay1, HIGH);
  digitalWrite(relay2, LOW);
  delay(2000);

  // Stop for 1 second
  digitalWrite(relay1, HIGH);
  digitalWrite(relay2, HIGH);
  delay(1000);
}
