#include "Multiplexacion.h"
// realizacion de las funciones de mis 4 constructores
Multiplexacion::Multiplexacion(int pina, int pinb, int pinc, int pind, int en0, int en1, int en2)
{
    arregloPinesBCD[0] = pina;
    arregloPinesBCD[1] = pinb;
    arregloPinesBCD[2] = pinc;
    arregloPinesBCD[3] = pind;
    arregloPinesEnable[0] = en0;
    arregloPinesEnable[1] = en1;
    arregloPinesEnable[2] = en2;
    cantidadDisplays = 3;
    for (int e = 0; e < cantidadDisplays; e++)
    {
        pinMode(arregloPinesBCD[e], OUTPUT);
        pinMode(arregloPinesEnable[e], OUTPUT);
    }
    periodo = 1000000 * frecuencia / cantidadDisplays;
}
Multiplexacion::Multiplexacion(int pina, int pinb, int pinc, int pind, int en0, int en1, int en2, int en3)
{
    arregloPinesBCD[0] = pina;
    arregloPinesBCD[1] = pinb;
    arregloPinesBCD[2] = pinc;
    arregloPinesBCD[3] = pind;
    arregloPinesEnable[0] = en0;
    arregloPinesEnable[1] = en1;
    arregloPinesEnable[2] = en2;
    arregloPinesEnable[3] = en3;
    cantidadDisplays = 4;
    for (int e = 0; e < cantidadDisplays; e++)
    {
        pinMode(arregloPinesBCD[e], OUTPUT);
        pinMode(arregloPinesEnable[e], OUTPUT);
    }
        //periodo = 1000000 * frecuencia / cantidadDisplays;
periodo = 1000000;
}
Multiplexacion::Multiplexacion(int pina, int pinb, int pinc, int pind, int en0, int en1, int en2, int en3, int en4)
{
    arregloPinesBCD[0] = pina;
    arregloPinesBCD[1] = pinb;
    arregloPinesBCD[2] = pinc;
    arregloPinesBCD[3] = pind;
    arregloPinesEnable[0] = en0;
    arregloPinesEnable[1] = en1;
    arregloPinesEnable[2] = en2;
    arregloPinesEnable[3] = en3;
    arregloPinesEnable[4] = en4;
    cantidadDisplays = 5;
    for (int e = 0; e < cantidadDisplays; e++)
    {
        pinMode(arregloPinesBCD[e], OUTPUT);
        pinMode(arregloPinesEnable[e], OUTPUT);
    }
        periodo = 1000000 * frecuencia / cantidadDisplays;

}
Multiplexacion::Multiplexacion(int pina, int pinb, int pinc, int pind, int en0, int en1, int en2, int en3, int en4, int en5)
{
    arregloPinesBCD[0] = pina;
    arregloPinesBCD[1] = pinb;
    arregloPinesBCD[2] = pinc;
    arregloPinesBCD[3] = pind;
    arregloPinesEnable[0] = en0;
    arregloPinesEnable[1] = en1;
    arregloPinesEnable[2] = en2;
    arregloPinesEnable[3] = en3;
    arregloPinesEnable[4] = en4;
    arregloPinesEnable[5] = en5;
    cantidadDisplays = 6;
    for (int e = 0; e < cantidadDisplays; e++)
    {
        pinMode(arregloPinesBCD[e], OUTPUT);
        pinMode(arregloPinesEnable[e], OUTPUT);
    }
  //      periodo = 1000000 * frecuencia / cantidadDisplays;
periodo = 12000;
}
// metodo para separar el digito en 6 digitos distintos
void Multiplexacion::separar(long _numero)
{
    for (int i = 0; cantidadDisplays >= i; i++)
    {
        digitos[i] = _numero % 10;
        _numero /= 10;
    }
}
// metodo para prender el numero correspondiente en el convertidor BCD
void Multiplexacion::decimalABinario(uint8_t numeroDec)
{
    String numeroSeleccionado = tablaDeBinarios[numeroDec];

    for (int i = 0; i < 4; i++)
    {
        if (numeroSeleccionado.charAt(i) == '1') // se lee el caracter del string por medio de chatAt(i)
        // siendo i la posicion del string que se quiere leer ya que este es una cadena de caracteres
        {
            digitalWrite(arregloPinesBCD[i], HIGH); // si el caracter es 1 se prende
        }
        else 
        {
            digitalWrite(arregloPinesBCD[i], LOW); // si el caracter es 0 se apaga
        }
    }
}
// Funcion para escribir el numero segun un numero de 4 cifras, en este primero se separa el numero y luego se prende el display deseado.
void Multiplexacion::update(long numeroEntero)
{
    
    if (micros() - tiempo >= periodo){
    long _numero = numeroEntero;
    separar(_numero);

        digitalWrite(arregloPinesEnable[i], LOW);
        i++;
        if (i == cantidadDisplays)
    {
        i=0;
    }
        decimalABinario(digitos[i]);
        digitalWrite(arregloPinesEnable[i], HIGH);

     
    tiempo = micros();
    }
}