#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

class Alarma {
  private:
    // atributos teclado
    byte rowPins[4] = {36, 30, 28, 40}; //pines de las filas
    byte colPins[4] = {26, 32, 34, 38}; //pines de las columnas
    char keys[4][4] = { // array bidimensional para nuestro teclado
      {'1', '2', '3', '>'},
      {'4', '5', '6', '<'},
      {'7', '8', '9' , '.'},
      {'*', '0', '#', '-'}
    };

    Keypad teclado = Keypad( makeKeymap(keys), rowPins, colPins, 4, 4 ); // constructor del teclado
    // atributo MQ2
    int  pinMQ2 = A0;
    int pinDMQ2;
    // atributos
    int buzzer[2];
    int sensoresMov[2];
    int puerta[3];
    int porton[3];
    int leds[4]; 
    char contrasena[4];
    bool armado ;
       bool estadoPuerta;
    bool estadoPorton;
  public:
    // constructores
    Alarma() {}

    Alarma( int mov1, int mov2) {

      sensoresMov[1] = mov1;
      sensoresMov[2] = mov2;
    }
    Alarma( int mov1, int mov2, int mq2, int led, int led1, int led2, int led3, int buz, int buz1 ) { // constructor que usamos
      sensoresMov[1] = mov1;
      sensoresMov[2] = mov2;
      leds[0] = led;
      leds[1] = led1;
      leds[2] = led2;
      leds[3] = led3;
      buzzer[0] = buz;
      buzzer[1] = buz1;
      pinDMQ2 = mq2;

 
    }

    // metodos
    void inicio() {
      pinMode(pinMQ2, INPUT);
      pinMode(sensoresMov[0], INPUT);
      pinMode(sensoresMov[1], INPUT);
      pinMode(puerta[0], OUTPUT);
      pinMode(puerta[1], OUTPUT);
      pinMode(puerta[3], OUTPUT);
      pinMode(porton[0], OUTPUT);
      pinMode(porton[1], OUTPUT);
      pinMode(porton[2], OUTPUT);
      pinMode(buzzer[0], OUTPUT);
      pinMode(buzzer[1], OUTPUT);
      for (int i = 0; i < 4; i ++) {
        pinMode(leds[i], OUTPUT);
    armado = false;
    estadoPuerta = false;
    estadoPorton = false;
      }
      // inicio del mq2

    }

 
    // sets

    void setSensoresMov(int pin, int desc) {
      sensoresMov[pin] =  desc;
    }
    void setPuerta(int pin, int pin1, int pin2) { // seteamos los pines de nuestra puerta 
      puerta[0] =  pin;
      puerta[1] =  pin1;
      puerta[2] =  pin2;
    }
       void setPorton(int pin, int pin1, int pin2) { // seteamos los pines de nuestro porton
      porton[0] =  pin;
      porton[1] =  pin1;
      porton[2] =  pin2;
    }
    
void abrirPorton(){
digitalWrite(porton[0], HIGH);
analogWrite(porton[1], 120);
delay (400);
digitalWrite(porton[0], LOW);
digitalWrite(porton[1], LOW);  

  }
  void cerrarPorton(){
digitalWrite(porton[0], HIGH);
analogWrite(porton[2], 120);
delay (300);
digitalWrite(porton[0], LOW);
digitalWrite(porton[2], LOW);  

  }
 
void abrirPuerta(){
digitalWrite(puerta[0], HIGH);
analogWrite(puerta[1], 120);
delay (400);
digitalWrite(puerta[0], LOW);
digitalWrite(puerta[1], LOW);  

  }
  void cerrarPuerta(){
digitalWrite(puerta[0], HIGH);
analogWrite(puerta[2], 120);
delay (300);
digitalWrite(puerta[0], LOW);
digitalWrite(puerta[2], LOW);  

  }
    void setLeds(int pin1, int pin2, int pin3, int pin4) {
      leds[0] =  pin1;
      leds[1] =  pin2;
      leds[2] =  pin3;
      leds[3] =  pin4;
    }
   void prenderleds() {
    for (int i = 0; i>4; i++){
      digitalWrite(leds[i], HIGH);
      
    }  }
    void apagarleds() {
      for (int i = 0; i>4; i++){
      digitalWrite(leds[i], LOW);
      
    } }
    // gets

    int getSensoresMov(int pin) {
      return sensoresMov[pin] ;
    }
    int getPuerta(int pin) {
      return puerta[pin];
    }
    // metodo teclado
    char tKey() {
      char key = teclado.getKey();
      return key;

    }

    // metodo buzzers
    void hacerSonar() {
      digitalWrite(buzzer[1], HIGH);
      digitalWrite(buzzer[0], HIGH);
    }
    void pararSonar() {
      digitalWrite(buzzer[1], LOW);
      digitalWrite(buzzer[0], LOW);
    }
    // metodo Mq2

    int leerMQ2 () { // lee el mq2, da un numero del 0 al 255 segun la cantidad de particulas de  Gas, h2, LPG, CO, Alcohol o propano que haya en el aire
      int lecturamq2 = analogRead(pinMQ2);
      return lecturamq2;
    }
    int getPinMQ2() {
      int  a = pinMQ2;
      return a; // devuelve el numero de pin, no el nuemro de analoico que se uso :D, con esto se podria hacer el set pero es mucho laburo
    }
    // no pude poner set pq para que me deje poner un pin analogico tengo que poner un entero constante :D
    // todo lo relacionado con la contraseña de la alarma
    void setContrasena (char num, char num1, char num2, char num3) {
      contrasena[0] = num;
      contrasena[1] = num1;
      contrasena[2] = num2;
      contrasena[3] = num3;
    }
    String getContrasena () {
String contra = "";
for (int i = 0; i < 4; i++){
      contra = contra + contrasena[i];
       
    }
    return contra;
    }
    bool compararContrasenas(char num, char num1, char num2, char num3) {
      if (contrasena[0] == num && contrasena[1] == num1 && contrasena[2] == num2 && contrasena[3] == num3) {
        return true;
      }
      else {
        return false;
      }
    }
    bool getArmado() {
      bool a = armado;
      return a;
    }
    void setArmado(bool numero) {
      if (numero) {
        armado = true;
      }else if (!numero) {
        armado = false;
      }
    }

    void cambiarArmado() {
      if (!armado) {
        armado = true;
      }else if (armado) {
        armado = false;
      }
    }

  bool getEstadoPuerta(){
    bool desc= estadoPuerta;
    return desc;
    }
    // cosas que faltan hacer
      
      
      
  

};
