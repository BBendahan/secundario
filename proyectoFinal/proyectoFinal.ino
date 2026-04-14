#include "Alarma.h"
Alarma casa( 2, 3, 8, 49, 50, 51, 52, 7, 6); // los ultimos 2  son para el inversor de giro
LiquidCrystal_I2C lcd(0x27, 16, 2); // no sabemos como ponerlo en la clase

bool ciclo1 = true;
int digIng = 0;
int cursor = 5;
bool inflamable = false;
void xd() {
  casa.hacerSonar();
}
void setup() {
  casa.setPuerta(5, 4 , 9);
  casa.setPorton(12, 11 ,10);
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  casa.inicio();
  casa.setContrasena('4', '6', '2', '3');
  lcd.setCursor (0, 1);
  lcd.print(casa.getContrasena());
  lcd.setCursor(cursor, 1);
  //int pin = casa.getSensoresMov(0);
  //int pin1 = casa.getSensoresMov(1);
  //attachInterrupt(digitalPinToInterrupt(pin), xd, RISING);
  //attachInterrupt(digitalPinToInterrupt(pin1), xd, RISING);
}
void loop() {
  
  // que suene la alarma cuando el mq2 detecte mucho gas
  if (casa.leerMQ2() < 100) {
    inflamable = true;
    casa.hacerSonar();
  }
  if (casa.leerMQ2() > 95 && inflamable == true) {
    inflamable = false;
    casa.pararSonar();
  }


  char resultado[4];
  char pulso = casa.tKey(); //leemos que se pulso una tecla
  if (pulso) {
    cursor++;
    resultado[digIng] = pulso;
    //if(!casa.compararContrasenas(resultado[0], resultado[1], resultado[2], resultado[3])){
    lcd.print(resultado[digIng]);
    digIng++;

  }
  bool comparacion = casa.compararContrasenas(resultado[0], resultado[1], resultado[2], resultado[3]);
  if (digIng == 4 && !comparacion) {
    digIng = 0;
    lcd.clear();
    ciclo1 = true;
  }

  if (digIng == 4 && comparacion) {
    lcd.clear();

    casa.cambiarArmado();
    ciclo1 = true;
    digIng = 0;
  }
  if (!casa.getArmado()) {
    // aca deberian deshabilitarse las interrupciones pero no funciona
    if (ciclo1) {
      lcd.setCursor (1, 0);
      lcd.print("  DES-ARMADO    ");
      cursor = 5;
      lcd.setCursor(cursor, 1);
      casa.abrirPuerta();
      casa.abrirPorton();
      casa.prenderleds();
      ciclo1 = false;
    }
    Serial.println(0);
  } else if (casa.getArmado()) {
    
    // aca deberian habilitarse las interrupciones pero no funciona
    if (ciclo1) {
      lcd.setCursor (1, 0);
      lcd.print("    ARMADO     ");
      cursor = 5;
      lcd.setCursor(cursor, 1);
      casa.cerrarPuerta();
      casa.cerrarPorton();
      casa.apagarleds();
      ciclo1 = false;
    }
    Serial.println(1);
  }
  Serial.println(analogRead(A0));
}
