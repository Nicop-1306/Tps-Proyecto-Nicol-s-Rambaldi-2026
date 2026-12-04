int buzzer = 3;

void melodiaAlegre() {
  tone(buzzer, 523, 200); 
  delay(150);
  tone(buzzer, 659, 200);
  delay(210);
  tone(buzzer, 784, 300);
  delay(300);
  noTone(buzzer);
}

void melodiaAlerta() {
  for (int i = 0; i < 3; i++) {
    tone(buzzer, 1000, 150);
    delay(200);
    tone(buzzer, 700, 150);
    delay(200);
  }
  noTone(buzzer);
}

void setup() {
  pinMode(buzzer, OUTPUT);
  melodiaAlegre();
  delay(500);
  melodiaAlerta();
}

void loop() {}