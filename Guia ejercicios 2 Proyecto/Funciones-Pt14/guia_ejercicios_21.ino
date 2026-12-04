int pirPin = 2;
int ledPin = 8;

void controlarLuzPorMovimiento() {
  int movimiento = digitalRead(pirPin);
  if (movimiento == HIGH) {
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }
}

void setup() {
  pinMode(pirPin, INPUT);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  controlarLuzPorMovimiento();
  delay(100);
}