#define NOTE_C4 262
#define NOTE_D4 294
#define NOTE_E4 330
#define NOTE_F4 349
#define NOTE_G4 392
#define NOTE_A4 440
#define NOTE_B4 494
#define NOTE_C5 523


const int BPM = 110;
const int BUZZER_PIN = 8;
const int PAUSA_ENTRE_LOOPS = 3;

const int notes[]   = { NOTE_C4, NOTE_E4, NOTE_G4, NOTE_E4, NOTE_F4, NOTE_G4, NOTE_A4, NOTE_G4,       0, NOTE_E4, NOTE_F4, NOTE_G4, NOTE_C5, NOTE_B4, NOTE_A4, NOTE_B4, NOTE_G4, NOTE_F4,       0, NOTE_D4, NOTE_F4, NOTE_A4, NOTE_G4, NOTE_E4, NOTE_G4, NOTE_C5, NOTE_A4, NOTE_G4, NOTE_F4, NOTE_E4, NOTE_D4, NOTE_E4, NOTE_G4, NOTE_E4, NOTE_D4, NOTE_C4,       0 };
const int figures[] = {       8,       8,       8,       8,       4,       4,       8,       8,      -8,       4,       4,       8,       8,       8,       4,       4,       8,       8,      -8,       8,       8,       8,       8,       4,       4,       8,       8,       8,       8,       4,       4,       8,       8,       4,       4,      16,      -8 };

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

void convert3to2(const int melody3[][3], int len, int melody2[], int tempo) {
  int duracionRedonda = (60000 * 4) / tempo;  // duración de una redonda en ms
  for (int i = 0; i < len; i++) {
    int duracion = melody3[i][1];
    if (duracion > 0) {
      int figura = duracionRedonda / duracion;
      melody2[i] = (melody3[i][0] == 0) ? -(figura * 2) : (figura * 2);
    } else {
      melody2[i] = 0;
    }
  }
}