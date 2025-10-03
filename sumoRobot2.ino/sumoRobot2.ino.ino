#include <ps5Controller.h>

// Definición de pines para los motores
const int motor1Pin1 = 2;
const int motor1Pin2 = 4;
const int motor2Pin1 = 14;
const int motor2Pin2 = 12;

void setup() {
  Serial.begin(115200);
  
  // Configurar pines
  pinMode(motor1Pin1, OUTPUT);
  pinMode(motor1Pin2, OUTPUT);
  pinMode(motor2Pin1, OUTPUT);
  pinMode(motor2Pin2, OUTPUT);
  
  // Iniciar PS5 Controller
  ps5.begin("4c:b9:9b:24:05:56");
}

// Función para convertir el valor del joystick (-128 a 127) a velocidad del motor (0 a 255)
int joystickToMotor(int8_t value) {
  // Mantener la zona muerta
  if (abs(value) < 10) return 0;
  
  // Convertir el rango del joystick (-128 a 127) a velocidad del motor (0 a 255)
  // Aquí aumentamos la pendiente para dar más potencia fuera de la zona muerta
  return map(abs(value), 10, 127, 40, 255); // Min velocidad: 50, Máx velocidad: 255
}

void loop() {
  if (ps5.isConnected()) {
    // Leer valores de los joysticks
    int8_t leftY = ps5.data.analog.stick.ly;   // -128 a 127 (negativo es adelante)
    int8_t rightY = ps5.data.analog.stick.ry;  // -128 a 127 (negativo es adelante)
    
    // Motor Izquierdo (controlado por joystick izquierdo)
    int velocidad_izq = joystickToMotor(leftY);
    if (leftY < 0) {  // Adelante
      analogWrite(motor1Pin1, velocidad_izq);
      analogWrite(motor1Pin2, 0);
    } else if (leftY > 0) {  // Atrás
      analogWrite(motor1Pin1, 0);
      analogWrite(motor1Pin2, velocidad_izq);
    } else {  // Detenido
      analogWrite(motor1Pin1, 0);
      analogWrite(motor1Pin2, 0);
    }
    
    // Motor Derecho (controlado por joystick derecho)
    int velocidad_der = joystickToMotor(rightY);
    if (rightY < 0) {  // Adelante
      analogWrite(motor2Pin1, velocidad_der);
      analogWrite(motor2Pin2, 0);
    } else if (rightY > 0) {  // Atrás
      analogWrite(motor2Pin1, 0);
      analogWrite(motor2Pin2, velocidad_der);
    } else {  // Detenido
      analogWrite(motor2Pin1, 0);
      analogWrite(motor2Pin2, 0);
    }
    
    // Imprimir valores para depuración
    Serial.print("LY: ");
    Serial.print(leftY);
    Serial.print(" Vel Izq: ");
    Serial.print(velocidad_izq);
    Serial.print(" | RY: ");
    Serial.print(rightY);
    Serial.print(" Vel Der: ");
    Serial.println(velocidad_der);
  }
  
  delay(20);
}