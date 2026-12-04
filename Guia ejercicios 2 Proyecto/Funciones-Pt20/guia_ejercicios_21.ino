int entradas[] = {2, 3};
int salidas[] = {8, 9, 10};

void setup() {
  Serial.begin(9600);
  configurarPines(entradas, 2, salidas, 3);
}

void loop() {}

void configurarPines(int ins[], int cantIns, int outs[], int cantOuts) {
  for (int i = 0; i < cantIns; i++) {
    pinMode(ins[i], INPUT);
  }

  for (int i = 0; i < cantOuts; i++) {
    pinMode(outs[i], OUTPUT);
  }

  Serial.println("Pines configurados");
}