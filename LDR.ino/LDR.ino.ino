#define LDR 34 // GPIO34 es un pin ADC válido

void setup() {
  Serial.begin(115200);
  delay(1000);
}

void loop() {
  int LDR_val = analogRead(LDR);
  Serial.println(LDR_val);
  delay(100);
}
