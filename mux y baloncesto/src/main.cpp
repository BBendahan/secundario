#include <arduino.h>
#include "Multiplexacion.h"
#include "Basket.h"

// pines para los pulsadores
const int pulsadores[] = {3, 2, A0, A1, A2, A3, A4, A5};
bool estados[] = {false, false, false, false, false, false, false, false};
bool estadosanteriores[] = {false, false, false, false, false, false, false, false};
// Pines para el convertidor BCD y los pines de habilitación de los displays
const int pina = 10;
const int pinb = 11;
const int pinc = 12;
const int pind = 13;
const int en0 = 4;
const int en1 = 5;
const int en2 = 6;
const int en3 = 7;
const int en4 = 8;
const int en5 = 9;

int puntos;
int puntos2;
long imprimir;
// Declaración de mis objetos
Multiplexacion mux(pina, pinb, pinc, pind, en0, en1, en2, en3, en4, en5);

Basket equipo1;
Basket equipo2;

void setup()
{
    // defino mis pulsadores como output
    for  (int i = 0; i < 8; i++)
    {
pinMode(pulsadores[i], INPUT);
    }
Multiplexacion mux(pina, pinb, pinc, pind, en0, en1, en2, en3);

    Serial.begin(9600);
}

void loop()
{
    for (int i = 0; i < 8; i++)
    {
        estados[i] = digitalRead(pulsadores[i]);
    }
    //incremento los puntos usando metodos de mi clase
    if (estadosanteriores[0] == HIGH && estados[0] == LOW)
    {
        equipo1.libre();
    }
    if (estadosanteriores[1] == HIGH && estados[1] == LOW)
    {
        equipo1.doble();
    }
    if (estadosanteriores[2] == HIGH && estados[2] == LOW)
    {
        equipo1.triple();
    }
     if (estadosanteriores[3] == HIGH && estados[3] == LOW)
    {
        equipo2.libre();
    }
    if (estadosanteriores[4] == HIGH && estados[4] == LOW)
    {
        equipo2.doble();
    }
    if (estadosanteriores[5] == HIGH && estados[5] == LOW)
    {
        equipo2.triple();
    }
    if (estadosanteriores[6] == HIGH && estados[6] == LOW)
    {
        equipo2.reset();
    }
    if (estadosanteriores[7] == HIGH && estados[7] == LOW)
    {
        equipo1.reset();
    }

    // pongo lo spuntos de los 2 equipo y multiplico por 1000 porque soy re capo
    puntos = equipo1.marcador();
    puntos2 = equipo2.marcador();

    imprimir = puntos*1000 + puntos2;


    mux.update(imprimir);


    for (int i = 0; i < 8; i++)
    {
        estadosanteriores[i] = estados[i];
    }
}
