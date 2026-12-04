int pinR = 9;
int pinG = 10;
int pinB = 11;

int L1[] = {122, 234, 21};
int L2[] = {33, 53, 155};
int L3[] = {200, 255, 12};
int* colores[] = {L1, L2, L3};

void setup() {
  pinMode(pinR, OUTPUT);
  pinMode(pinG, OUTPUT);
  pinMode(pinB, OUTPUT);
}

void loop() {
  for (int i = 0; i < 3; i++) {
    analogWrite(pinR, colores[i][0]);
    analogWrite(pinG, colores[i][1]);
    analogWrite(pinB, colores[i][2]);
    delay(1000);
  }
}