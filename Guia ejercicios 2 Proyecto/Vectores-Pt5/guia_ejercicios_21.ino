int led1 = 9;
int led2 = 6;
int seq1[] = {1, 0, 0, 1, 1, 0, 1, 1};
int seq2[] = {0, 1, 0, 1, 0, 0, 1, 0};

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
}

void loop() {
  for (int i = 0; i < 8; i++) {
    digitalWrite(led1, seq1[i]);
    digitalWrite(led2, seq2[i]);
    delay(400);
  }
}