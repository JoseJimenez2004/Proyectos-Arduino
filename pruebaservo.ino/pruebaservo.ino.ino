#include <FNQR.h>
#include <FNQRBasic.h>
#include <FNQRComm.h>
#include <FNQROrders.h>
#include <FNQRRemote.h>

#include <Servo.h>

// Definimos los servos
Servo servoCadera1, servoRodilla1, servoTobillo1;
Servo servoCadera2, servoRodilla2, servoTobillo2;
Servo servoCadera3, servoRodilla3, servoTobillo3;
Servo servoCadera4, servoRodilla4, servoTobillo4;

// Ángulos base de cada servo (ajusta según el armado del robot)
int caderaBase[4] = {90, 90, 90, 90};
int rodillaBase[4] = {90, 90, 90, 90};
int tobilloBase[4] = {90, 90, 90, 90};

// Movimientos para avanzar y levantar la pata
int pasoCaderaAdelante = 30;
int pasoRodillaSubir = 20;
int pasoTobilloAjuste = 15; // Ajusta el ángulo del tobillo para levantar el pie

// Tiempo de espera entre movimientos
int delayPaso = 300;

void setup() {
  // Asignamos cada servo a sus respectivos pines
  servoCadera1.attach(3); servoRodilla1.attach(4); servoTobillo1.attach(5);
  servoCadera2.attach(6); servoRodilla2.attach(7); servoTobillo2.attach(8);
  servoCadera3.attach(9); servoRodilla3.attach(10); servoTobillo3.attach(11);
  servoCadera4.attach(12); servoRodilla4.attach(13); servoTobillo4.attach(14);

  // Posición inicial para los servos
  inicializarPosicion();
}

void loop() {
  // Fase 1: Mover patas 1 y 3 hacia adelante
  moverPata(1, pasoCaderaAdelante, pasoRodillaSubir, pasoTobilloAjuste);
  moverPata(3, pasoCaderaAdelante, pasoRodillaSubir, pasoTobilloAjuste);
  delay(delayPaso);

  // Bajar patas 1 y 3 a posición base
  moverPata(1, -pasoCaderaAdelante, -pasoRodillaSubir, -pasoTobilloAjuste);
  moverPata(3, -pasoCaderaAdelante, -pasoRodillaSubir, -pasoTobilloAjuste);
  delay(delayPaso);

  // Fase 2: Mover patas 2 y 4 hacia adelante
  moverPata(2, pasoCaderaAdelante, pasoRodillaSubir, pasoTobilloAjuste);
  moverPata(4, pasoCaderaAdelante, pasoRodillaSubir, pasoTobilloAjuste);
  delay(delayPaso);

  // Bajar patas 2 y 4 a posición base
  moverPata(2, -pasoCaderaAdelante, -pasoRodillaSubir, -pasoTobilloAjuste);
  moverPata(4, -pasoCaderaAdelante, -pasoRodillaSubir, -pasoTobilloAjuste);
  delay(delayPaso);
}

// Función para mover una pata específica
void moverPata(int pata, int pasoCadera, int pasoRodilla, int pasoTobillo) {
  switch (pata) {
    case 1:
      servoCadera1.write(caderaBase[0] + pasoCadera);
      servoRodilla1.write(rodillaBase[0] + pasoRodilla);
      servoTobillo1.write(tobilloBase[0] + pasoTobillo);
      break;
    case 2:
      servoCadera2.write(caderaBase[1] + pasoCadera);
      servoRodilla2.write(rodillaBase[1] + pasoRodilla);
      servoTobillo2.write(tobilloBase[1] + pasoTobillo);
      break;
    case 3:
      servoCadera3.write(caderaBase[2] + pasoCadera);
      servoRodilla3.write(rodillaBase[2] + pasoRodilla);
      servoTobillo3.write(tobilloBase[2] + pasoTobillo);
      break;
    case 4:
      servoCadera4.write(caderaBase[3] + pasoCadera);
      servoRodilla4.write(rodillaBase[3] + pasoRodilla);
      servoTobillo4.write(tobilloBase[3] + pasoTobillo);
      break;
  }
}

// Posiciona todas las patas en el ángulo base al iniciar
void inicializarPosicion() {
  servoCadera1.write(caderaBase[0]);
  servoRodilla1.write(rodillaBase[0]);
  servoTobillo1.write(tobilloBase[0]);
  
  servoCadera2.write(caderaBase[1]);
  servoRodilla2.write(rodillaBase[1]);
  servoTobillo2.write(tobilloBase[1]);
  
  servoCadera3.write(caderaBase[2]);
  servoRodilla3.write(rodillaBase[2]);
  servoTobillo3.write(tobilloBase[2]);
  
  servoCadera4.write(caderaBase[3]);
  servoRodilla4.write(rodillaBase[3]);
  servoTobillo4.write(tobilloBase[3]);
  
  delay(1000); // Tiempo para estabilizar los servos
}
