#define NUM_MUESTRAS 20

void setup() {
  Serial.begin(115200);
  delay(1000);

  analogReadResolution(12);
  analogSetAttenuation(ADC_6db);
}

void loop() {
  long suma = 0;
  for (int i = 0; i < NUM_MUESTRAS; i++) {
    suma += analogRead(34);
    delay(10);  // pequeño delay para estabilizar lecturas
  }
  
  float valorPromedio = suma / (float)NUM_MUESTRAS;
  float voltaje = (valorPromedio / 4095.0) * 2.0;  // Escala a 2V máximo

  float temperatura = 138.89 * (voltaje - 1.0);

  Serial.print("ADC Promedio: ");
  Serial.print(valorPromedio);
  Serial.print(" | Voltaje: ");
  Serial.print(voltaje, 3);
  Serial.print(" V | Temperatura: ");
  Serial.print(temperatura, 2);
  Serial.println(" °C");

  delay(1000);
}