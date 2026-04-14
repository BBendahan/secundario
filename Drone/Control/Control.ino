#include <SPI.h>
#include <RF24.h>

RF24 radio(7, 8);  // pines de la radio, en el mega conectados a 7 el naranja y a 8 el amarillo  

const byte identificacion[6] = "00002"; // define el canal que vamos a usar en el rf

// pines del joystick 1
#define VRy  0  //A0
#define VRx  1  //A1
int lecturay = 0;
int lecturax = 0;

String pepe;

void setup() {
  radio.begin();
  radio.openWritingPipe(identificacion);
  radio.setPALevel(RF24_PA_MIN);
  radio.stopListening();
  Serial.begin(115200);
}

void loop() {
  lecturax = analogRead(VRx);
  lecturay = analogRead(VRy);
  
  pepe = String(lecturax) + String(lecturay);

  char caca[32];
  pepe.toCharArray(caca, 32);

  Serial.println("Se envio:");
  radio.write(&caca, 32);

  Serial.println(pepe);
} 
