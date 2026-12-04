#define NOTE_C3 131
#define NOTE_D3 147
#define NOTE_E3 165
#define NOTE_F3 175
#define NOTE_G3 196
#define NOTE_A3 220
#define NOTE_C4 262

const int BPM = 110;
const int BUZZER_PIN = 8;
const int PAUSA_ENTRE_LOOPS = 3;

const int notes[]   = { NOTE_C3, NOTE_G3, NOTE_E3, NOTE_G3, NOTE_F3, NOTE_C4, NOTE_E3,       0, NOTE_C3, NOTE_E3, NOTE_G3, NOTE_G3, NOTE_F3, NOTE_A3, NOTE_G3, NOTE_D3,       0, NOTE_D3, NOTE_A3, NOTE_F3, NOTE_G3, NOTE_C3, NOTE_G3, NOTE_E3, NOTE_G3, NOTE_A3, NOTE_E3, NOTE_F3, NOTE_D3, NOTE_G3, NOTE_G3, NOTE_C3, NOTE_E3, NOTE_G3, NOTE_E3, NOTE_C3,       0 };
const int figures[] = {       8,       8,       8,       8,       8,       8,       8,      -8,       8,       8,       8,       8,       4,       4,       8,       8,      -8,       8,       8,       8,       8,       4,       4,       4,       4,       8,       8,       8,       8,       8,       8,       4,       4,       4,       4,       8,      -8 };

const int MELODY_LENGTH = sizeof(notes) / sizeof(notes[0]);

void playNote(int note, int duration);
void playMelody(const int notes[], const int figures[], int length);
void pauseBetweenLoops(int seconds);
int cuadritosToDuration(int cuadritos);
void convert3to2(const int melody3[][3], int len, int melody2[], int tempo);

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  playMelody(notes, figures, MELODY_LENGTH);
  pauseBetweenLoops(PAUSA_ENTRE_LOOPS);
}

int cuadritosToDuration(int cuadritos) {
  long duracionNegra = 60000L / BPM;
  return (int)((abs(cuadritos) * duracionNegra) / 8);
}

void playNote(int note, int duration) {
  if (note == 0) {
    noTone(BUZZER_PIN);
    delay(duration);
  } else {
    tone(BUZZER_PIN, note, (duration * 9) / 10);
    delay(duration);
    noTone(BUZZER_PIN);
  }
}

void playMelody(const int notes[], const int figures[], int length) {
  for (int i = 0; i < length; i++) {
    int duration = cuadritosToDuration(figures[i]);
    if (figures[i] < 0 || notes[i] == 0) {
      playNote(0, duration);
    } else {
      playNote(notes[i], duration);
    }
  }
}

void pauseBetweenLoops(int seconds) {
  noTone(BUZZER_PIN);
  delay(seconds * 1000L);
}