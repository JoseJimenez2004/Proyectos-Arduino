#include <LiquidCrystal.h>

// Pines para el LCD (RS, E, D4, D5, D6, D7)
LiquidCrystal lcd(7, 6, 5, 4, 3, 2); // LCD 1602A

const int pinVsTemp = A1; // Entrada para voltaje y temperatura
const int pinVBE = A2;     // Entrada para VBE
const int numLecturas = 20; // Muestras para promedio

void setup() {
  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("VI:");
  lcd.setCursor(8, 0);
  lcd.print("VBE:");
  lcd.setCursor(0, 1);
  lcd.print("Temp:");
}

void loop() {
  long sumaVI = 0;
  long sumaVBE = 0;

  for (int i = 0; i < numLecturas; i++) {
    sumaVI += analogRead(pinVsTemp);
    sumaVBE += analogRead(pinVBE);
    delay(5);
  }

  float promedioVI = sumaVI / (float)numLecturas;
  float promedioVBE = sumaVBE / (float)numLecturas;

  float voltajeVI = promedioVI * (5.0 / 1023.0);
  float voltajeVBE = promedioVBE * (5.0 / 1023.0);
  float temperatura = (voltajeVI / 5.0) * 100.0;

  // Mostrar voltaje VI (2 decimales)
  lcd.setCursor(3, 0);
  lcd.print(voltajeVI, 2);
  lcd.print("V");

  // Mostrar voltaje VBE (3 decimales)
  lcd.setCursor(12, 0);
  lcd.print(voltajeVBE, 3);

  // Mostrar temperatura con 1 decimal
  lcd.setCursor(6, 1);
  lcd.print(temperatura, 1);
  lcd.print("C");

  delay(680);
}