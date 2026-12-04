int vector1[5];
int vector2[5];

void setup() {
  Serial.begin(9600);
  randomSeed(analogRead(A0));

  llenarMultiplosDe10(vector1, 5);
  for (int i = 0; i < 5; i++) {
    Serial.print(vector1[i]);
    Serial.print(" ");
  }
  Serial.println();

  llenarMultiplosDe10(vector2, 5);
  for (int i = 0; i < 5; i++) {
    Serial.print(vector2[i]);
    Serial.print(" ");
  }
  Serial.println();
}

void loop() {}

void llenarMultiplosDe10(int vec[], int tam) {
  for (int i = 0; i < tam; i++) {
    int n = random(0, 11);
    vec[i] = n * 10;
  }
}