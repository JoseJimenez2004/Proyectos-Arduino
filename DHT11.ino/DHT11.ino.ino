#include <DHTesp.h>

DHTesp dht;
void setup() {
  dht.setup(22, DHTesp::DHT11);
  Serial.begin(115200);
  delay(2000); // Inicialización
} 

void loop() {
  TempAndHumidity data = dht.getTempAndHumidity();
  if (isnan(data.temperature) || isnan(data.humidity)) {
    Serial.println("Error al leer el sensor DHT");
  } else {
    Serial.print("Temperatura: ");
    Serial.println(data.temperature);
    Serial.print("Humedad: ");
    Serial.println(data.humidity);
  }
  delay(1000);
}
