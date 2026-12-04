int buzzer = 3;
int nums[10];

void setup() {
  Serial.begin(9600);
  pinMode(buzzer, OUTPUT);
  randomSeed(analogRead(A0));

  for (int i = 0; i < 10; i++) {
    nums[i] = random(1, 11);
    Serial.print(nums[i]);
    Serial.print(" ");

    if (nums[i] == 5) {
      tone(buzzer, 1000, 400);
      delay(450);
    } else {
      delay(500);
    }
  }
  Serial.println();
}

void loop() {}