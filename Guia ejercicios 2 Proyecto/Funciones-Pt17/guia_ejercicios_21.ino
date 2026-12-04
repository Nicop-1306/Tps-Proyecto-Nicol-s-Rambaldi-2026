int numeros[] = {4, 15, 2, 9, 20};

void ordenarMayorAMenor(int vec[], int tam) {
  int aux = 0;
  for (int i = 0; i < tam; i++) {
    for (int j = 0; j < tam - 1; j++) {
      if (vec[j] < vec[j + 1]) {
        aux = vec[j];
        vec[j] = vec[j + 1];
        vec[j + 1] = aux;
      }
    }
  }
}

void setup() {
  Serial.begin(9600);
  ordenarMayorAMenor(numeros, 5);

  for (int i = 0; i < 5; i++) {
    Serial.print(numeros[i]);
    Serial.print(" ");
  }
  Serial.println();
}

void loop() {}