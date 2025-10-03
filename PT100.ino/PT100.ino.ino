#include <DHTesp.h>

// Declaración para el sensor DHT11
DHTesp dht;

// Pin para el LDR
#define LDR 34 // GPIO34 es un pin ADC válido
#define MOC1 16  // Pin para el MOC1 
#define MOTOR1 18 // Pin para el MOTOR1
#define MOTOR2 17 // Pin para el MOTOR2

// Pin para el PT100 (conectado al pin 34)
#define PT100_PIN 34  // Pin analógico donde está conectado el PT100

// Variables para lectura y cálculo del PT100
int pinRead1 = 0;
float sensorValue1 = 0;
float resistencia = 0;
float temperatura = 0;

// Variable para almacenar el estado actual del MOC1
bool estadoMOC1 = LOW;

void setup() {
  // Configuración inicial
  Serial.begin(115200);
  dht.setup(22, DHTesp::DHT11);  // Configura el sensor DHT11

  // Configuración de pines de salida
  pinMode(MOC1, OUTPUT);
  pinMode(MOTOR1, OUTPUT);
  pinMode(MOTOR2, OUTPUT);

  // Inicializar estados
  digitalWrite(MOC1, estadoMOC1);
  digitalWrite(MOTOR1, LOW);
  digitalWrite(MOTOR2, LOW);

  // Configuración del ADC del ESP32
  analogReadResolution(12);      // Resolución a 12 bits (0-4095)
  analogSetAttenuation(ADC_11db); // Atenuación para rango de voltaje hasta ~3.6V

  Serial.println("Iniciando sistema...");
}

void l
