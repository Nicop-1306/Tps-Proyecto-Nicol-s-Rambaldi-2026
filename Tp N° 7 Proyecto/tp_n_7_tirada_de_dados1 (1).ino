#include <Adafruit_NeoPixel.h>

int PIN_NEOPIXEL = 6;
int PIN_BOTON    = 2;
int PIN_BUZZER   = 3;

int LEDS_POR_TIRA  = 6;
int TIRAS_POR_DADO = 4;
int LEDS_POR_DADO  = LEDS_POR_TIRA * TIRAS_POR_DADO; // 24
int TOTAL_LEDS     = LEDS_POR_DADO * 2;               // 48
int LEDS_POR_VALOR = 4;                              // 24 / 6 = 4

Adafruit_NeoPixel strip(TOTAL_LEDS, PIN_NEOPIXEL, NEO_GRB + NEO_KHZ800);

int ultimoEstadoBoton = HIGH;
unsigned long ultimoTiempoBoton = 0;
const unsigned long DEBOUNCE_MS = 50;

// 6 colores distintos, uno para cada bloque de 4 LEDs (valores 1 a 6)
uint32_t colorPorBloque(int indiceBloque) {
  switch (indiceBloque) {
    case 0: return strip.Color(255, 0, 0);     // 1° bloque (1): Rojo
    case 1: return strip.Color(255, 200, 0);   // 2° bloque (2): Amarillo
    case 2: return strip.Color(0, 255, 60);    // 3° bloque (3): Verde
    case 3: return strip.Color(0, 220, 255);   // 4° bloque (4): Cian
    case 4: return strip.Color(40, 80, 255);   // 5° bloque (5): Azul
    case 5: return strip.Color(220, 0, 255);   // 6° bloque (6): Magenta
    default: return strip.Color(255, 255, 255);
  }
}

void mostrarDados(int d1, int d2, bool forzarColorUnico = false, uint32_t colorUnico = 0) {
  strip.clear();

  int encendidosD1 = d1 * LEDS_POR_VALOR;
  int encendidosD2 = d2 * LEDS_POR_VALOR;

  // Dado 1: LEDs 0 a 23
  for (int i = 0; i < encendidosD1; i++) {
    int bloque = i / LEDS_POR_VALOR;
    uint32_t col = forzarColorUnico ? colorUnico : colorPorBloque(bloque);
    strip.setPixelColor(i, col);
  }

  // Dado 2: LEDs 24 a 47
  for (int i = 0; i < encendidosD2; i++) {
    int bloque = i / LEDS_POR_VALOR;
    uint32_t col = forzarColorUnico ? colorUnico : colorPorBloque(bloque);
    strip.setPixelColor(LEDS_POR_DADO + i, col);
  }

  strip.show();
}

void festejarVictoria(int d1, int d2) {
  uint32_t colorVictoria = strip.Color(0, 255, 80);

  for (int ciclo = 0; ciclo < 5; ciclo++) {
    tone(PIN_BUZZER, 880 + ciclo * 120, 140);
    mostrarDados(d1, d2, true, colorVictoria);
    delay(180);

    strip.clear();
    strip.show();
    delay(120);
  }

  noTone(PIN_BUZZER);
  // Vuelve a mostrar el resultado final con los colores por bloque
  mostrarDados(d1, d2, false);
}

void realizarTirada() {
  // Animación rápida antes del resultado final
  for (int paso = 0; paso < 10; paso++) {
    int temp1 = random(1, 7);
    int temp2 = random(1, 7);
    mostrarDados(temp1, temp2, false);
    delay(75 + paso * 8);
  }

  // Resultado final
  int dado1 = random(1, 7);
  int dado2 = random(1, 7);
  mostrarDados(dado1, dado2, false);

  Serial.print("Dado 1: ");
  Serial.print(dado1);
  Serial.print(" | Dado 2: ");
  Serial.print(dado2);
  Serial.print(" | Suma: ");
  Serial.println(dado1 + dado2);

  if (dado1 + dado2 == 7) {
    festejarVictoria(dado1, dado2);
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_BOTON, INPUT_PULLUP);
  pinMode(PIN_BUZZER, OUTPUT);

  strip.begin();
  strip.setBrightness(80);
  strip.clear();
  strip.show();

  randomSeed(analogRead(A0));
}

void loop() {
  int lectura = digitalRead(PIN_BOTON);
  unsigned long ahora = millis();

  // Un solo toque (flanco de bajada con antirebote)
  if (lectura == LOW && ultimoEstadoBoton == HIGH && (ahora - ultimoTiempoBoton) > DEBOUNCE_MS) {
    ultimoTiempoBoton = ahora;
    realizarTirada();
  }

  ultimoEstadoBoton = lectura;
}