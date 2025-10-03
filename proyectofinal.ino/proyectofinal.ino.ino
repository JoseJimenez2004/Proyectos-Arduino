#include <DHT.h>

#define DHTPIN 2
#define pinPT100 34
#define pinLDR 4

#define salidaDerecha 19
#define salidaIzquierda 18
#define actuador1 23
#define actuador2 22

#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

const float Vref = 3.3;
const int resolucionADC = 4095;

const float tempMin = 0.0;
const float tempMax = 100.0;

const float lumensMax = 10000.0;
const float lumensMin = 0.0;

// Número de muestras para promedio
const int samples = 10; 

float adcToTemperature(int adcValue) {
  return tempMin + ((adcValue * (tempMax - tempMin)) / resolucionADC);
}

float adcToLumens(int adcValue) {
  return lumensMin + ((adcValue * (lumensMax - lumensMin)) / resolucionADC);
}

void setup() {
  Serial.begin(9600);
  analogReadResolution(12); // Configurar resolución ADC a 12 bits
  dht.begin();             // Inicializar el DHT11

  pinMode(salidaDerecha, OUTPUT);
  pinMode(salidaIzquierda, OUTPUT);
  pinMode(actuador1, OUTPUT);
  pinMode(actuador2, OUTPUT);

  digitalWrite(salidaDerecha, LOW);
  digitalWrite(salidaIzquierda, LOW);
  digitalWrite(actuador1, LOW);
  digitalWrite(actuador2, LOW);
}

void loop() {
  int rawPT100 = 0, rawLDR = 0;
  float avgPT100 = 0.0, avgLDR = 0.0;

  // Promediar lecturas del PT100 y LDR
  for (int i = 0; i < samples; i++) {
    rawPT100 = analogRead(pinPT100);
    rawLDR = analogRead(pinLDR);
    avgPT100 += rawPT100;
    avgLDR += rawLDR;
    delay(10);
  }

  avgPT100 /= samples;
  avgLDR /= samples;

  float temperatura = adcToTemperature(avgPT100);
  float lumens = adcToLumens(avgLDR);

  float humedad = dht.readHumidity();

  if (temperatura >= 0 && temperatura <= 15) {
    digitalWrite(salidaDerecha, HIGH);
    digitalWrite(salidaIzquierda, LOW);
  } else if (temperatura >= 30) {
    digitalWrite(salidaDerecha, LOW);
    digitalWrite(salidaIzquierda, HIGH);
  } else if(temperatura > 15 && temperatura < 30){
    digitalWrite(salidaDerecha, LOW);
    digitalWrite(salidaIzquierda, LOW);
  }

  // Control de luz
  if (lumens < 8400.0) { // 45% de 1000
    digitalWrite(actuador1, HIGH);
  } else {
    digitalWrite(actuador1, LOW);
  }

  // Control de humedad
  if (!isnan(humedad)) {
    if (humedad < 40.0) {
      digitalWrite(actuador2, LOW);
    } else if (humedad >= 60.0) {
      digitalWrite(actuador2, HIGH);
    }
  }

  if (isnan(humedad)) {
    Serial.println("Error al leer el sensor DHT11");
  } else {
    // Formato de salida solicitado: temp:25.5,hum:60.2,light:300
    Serial.print("temp:"); Serial.print(temperatura, 2);
    Serial.print(",hum:"); Serial.print(humedad, 2);
    Serial.print(",light:"); Serial.println(lumens, 2);
  }

  delay(300); // Pausa entre iteraciones
}