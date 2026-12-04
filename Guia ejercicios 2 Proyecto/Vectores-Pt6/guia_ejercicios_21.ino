int vec[] = {2, 6, 10, 11};

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 4; i++) {
    Serial.print("Multiplos de ");
    Serial.print(vec[i]);
    Serial.print(": ");
    for (int m = 1; m <= 5; m++) {
      Serial.print(vec[i] * m);
      Serial.print(" ");
    }
    Serial.println();
  }
}

void loop() {}