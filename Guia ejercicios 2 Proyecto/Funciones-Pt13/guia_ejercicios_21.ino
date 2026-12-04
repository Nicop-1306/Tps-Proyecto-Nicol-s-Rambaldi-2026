#include <LiquidCrystal.h>

LiquidCrystal lcd (8, 9, 10, 11, 12, 13);

void mostrarBienvenida() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Bienvenido!");
}

void mostrarInicioJuego() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Inicio de juego");
}

void mostrarFinJuego() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Fin del juego");
}

void mostrarPuntuacion() {
  int puntaje = random(10, 101);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Puntuacion:");
  lcd.setCursor(0, 1);
  lcd.print(puntaje);
}

void setup() {
  lcd.begin(16, 2);
  randomSeed(analogRead(A0));

  mostrarBienvenida();
  delay(1500);
  mostrarInicioJuego();
  delay(1500);
  mostrarPuntuacion();
  delay(2000);
  mostrarFinJuego();
}

void loop() {}