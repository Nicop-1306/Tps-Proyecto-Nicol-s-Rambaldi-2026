int pines[] = {4, 6, 8, 10, 12};

void encenderTodos(int vec[], int tam) {
  for (int i = 0; i < tam; i++) {
    digitalWrite(vec[i], HIGH);
  }
}

void setup() {
  for (int i = 0; i < 5; i++) {
    pinMode(pines[i], OUTPUT);
  }
  encenderTodos(pines, 5);
}

void loop() {}