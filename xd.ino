#include <Servo.h>
#include <Adafruit_LiquidCrystal.h>

#define ARRAY_LEN(array) (sizeof(array) / sizeof(array[0]))

#define Gb3 208
#define C4 262
#define F3 175
#define A3 220

#define PIR 2
#define BUZZER 8
#define SERVO 9

#define ROJO 6
#define VERDE 5
#define AZUL 3

#define POT A0
#define TEMP A1

Servo servo1;
Adafruit_LiquidCrystal lcd(0);

String ultimoTexto = "";

const int midi1[10][3] = {
  {Gb3, 115, 0},
  {C4, 115, 0},
  {Gb3, 115, 0},
  {F3, 115, 0},
  {A3, 115, 115},
  {Gb3, 115, 0},
  {C4, 115, 0},
  {Gb3, 115, 0},
  {F3, 115, 0},
  {A3, 115, 0}
};

void detectarMovimiento(int pin, int &movimiento) {
  movimiento = digitalRead(pin);
}

float detectarTemperatura(int pin) {
  int valor = analogRead(pin);
  float voltaje = valor * 5.0 / 1023.0;

  return (voltaje - 0.5) * 100.0;
}

void color(int r, int g, int b) {
  analogWrite(ROJO, r);
  analogWrite(VERDE, g);
  analogWrite(AZUL, b);
}

void actualizarTemperatura(int pin, String &estado) {
  float temperatura = detectarTemperatura(pin);

  if (temperatura > 40) {
    color(255, 0, 0);
    estado = "LED: ROJO";
  }
  else {
    color(0, 255, 0);
    estado = "LED: AZUL";
  }
}

void mostrarLCD(String texto) {
  if (texto != ultimoTexto) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(texto);
    ultimoTexto = texto;
  }
}

int obtenerRepeticiones(int pin) {
  int valor = analogRead(pin);
  int porcentaje = map(valor, 0, 1023, 0, 100);

  if (porcentaje < 10) {
    return 8;
  }
  else if (porcentaje <= 70) {
    return 2;
  }
  else {
    return 5;
  }
}

void moverServo(int repeticiones, int pinTemp, String &estado) {
  mostrarLCD("Servo moviendose");

  for (int i = 0; i < repeticiones; i++) {
    actualizarTemperatura(pinTemp, estado);

    servo1.write(90);
    delay(500);

    servo1.write(0);
    delay(500);
  }
}

void playMidi(int pin, const int notes[][3], size_t len) {
  for (int i = 0; i < len; i++) {
    tone(pin, notes[i][0]);
    delay(notes[i][1]);
    noTone(pin);
    delay(notes[i][2]);
  }
}

void sonarMelodia(int pin) {
  color(0, 255, 0);
  mostrarLCD("Melodia");

  playMidi(pin, midi1, ARRAY_LEN(midi1));
}

void setup() {
  pinMode(PIR, INPUT);
  pinMode(BUZZER, OUTPUT);

  pinMode(ROJO, OUTPUT);
  pinMode(VERDE, OUTPUT);
  pinMode(AZUL, OUTPUT);

  servo1.attach(SERVO);
  servo1.write(0);

  lcd.begin(16, 2);
  lcd.setBacklight(1);

  delay(2000);
}

void loop() {
  int movimiento;
  String estado;

  detectarMovimiento(PIR, movimiento);

  actualizarTemperatura(TEMP, estado);

  if (movimiento == HIGH) {
    int repeticiones = obtenerRepeticiones(POT);

    moverServo(repeticiones, TEMP, estado);

    sonarMelodia(BUZZER);

    while (digitalRead(PIR) == HIGH) {
      delay(50);
    }
  }

  actualizarTemperatura(TEMP, estado);

  mostrarLCD(estado);

  delay(100);
}