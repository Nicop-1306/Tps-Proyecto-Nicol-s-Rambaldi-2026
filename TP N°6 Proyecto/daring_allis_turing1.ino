
int pinTemp = A0; // Sensor de temperatura
int pinPIR  = 2;  // Sensor de movimiento PIR
int pinFan  = 9;  // Motor DC
int pinLamp = 7;  // Bombilla 12V

float leerTemperaturaC() {
int lectura = analogRead(pinTemp);
float voltaje = lectura * (5.0 / 1023.0);
return (voltaje - 0.5) * 100.0;
}

int calcularVelocidadPWM(float tempC) {
  if (tempC <= 15.0) {
    return 50;
  } else if (tempC <= 30.0) {
    float pwm = 50.0 + ((tempC - 15.0) / (30.0 - 15.0)) * (150.0 - 50.0);
    return constrain((int)round(pwm), 50, 150);
  } else if (tempC < 50.0) {
    float pwm = 150.0 + ((tempC - 30.0) / (50.0 - 30.0)) * (255.0 - 150.0);
    return constrain((int)round(pwm), 150, 255);
  } else {
    return 255;
  }
}

void setup() {
  pinMode(pinPIR, INPUT);
  pinMode(pinFan, OUTPUT);
  pinMode(pinLamp, OUTPUT);

  analogWrite(pinFan, 0);
  digitalWrite(pinLamp, LOW);

  Serial.begin(9600);
}

void loop() {
  float tempC = leerTemperaturaC();
  bool hayPersona = (digitalRead(pinPIR) == HIGH);

  if (hayPersona) {
    digitalWrite(pinLamp, HIGH);
  } else {
    digitalWrite(pinLamp, LOW);
  }

  int velocidadPWM = 0;
  if (tempC > 50.0) {
    velocidadPWM = 255;
  } else if (hayPersona) {
    velocidadPWM = calcularVelocidadPWM(tempC);  } else {
    velocidadPWM = 0;
  }

  analogWrite(pinFan, velocidadPWM);

  Serial.print("Temp: ");
  Serial.print(tempC, 1);
  Serial.print(" C | Persona: ");
  Serial.print(hayPersona ? "SI" : "NO");
  Serial.print(" | Lampara: ");
  Serial.print(hayPersona ? "ON" : "OFF");
  Serial.print(" | Ventilador PWM: ");
  Serial.println(velocidadPWM);

  delay(250);
}