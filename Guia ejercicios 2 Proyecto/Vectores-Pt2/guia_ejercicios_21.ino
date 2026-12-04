int vec[] = {10, 4, 2};
int aux = 0;

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 2; j++) {
      if (vec[j] > vec[j + 1]) {
        aux = vec[j];
        vec[j] = vec[j + 1];
        vec[j + 1] = aux;
      }
    }
  }
  Serial.print("Ordenado: ");
  for (int i = 0; i < 3; i++) {
    Serial.print(vec[i]);
    Serial.print(" ");
  }
  Serial.println();
}

void loop() {}