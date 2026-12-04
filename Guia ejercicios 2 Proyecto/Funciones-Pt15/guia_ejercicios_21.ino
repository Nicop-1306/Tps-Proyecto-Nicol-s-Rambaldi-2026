int lanzarDado(int lados) {
  int resultado = random(1, lados + 1);
  return resultado;
}

void setup() {
  Serial.begin(9600);
  randomSeed(analogRead(A0));

  int tirada = lanzarDado(6);
  Serial.print("Salio un: ");
  Serial.println(tirada);
}

void loop() {}