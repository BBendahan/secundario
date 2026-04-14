    #include <Arduino.h>
#ifndef Multiplexacion_h
#define Multiplexacion_h



class Multiplexacion {
// declaracion de las partes privadas de mi codigo, en este caso mis atributos
private:
int i;
    int cantidadDisplays;
    int arregloPinesEnable[6] = {0, 0, 0, 0, 0, 0};
    int arregloPinesBCD[4];
    int periodo;
    #define frecuencia  60
    uint32_t tiempo;
    int digitos[6] = { 0, 0, 0, 0, 0, 0};
    String tablaDeBinarios[10] = {"0000", "0001", "0010", "0011", "0100", "0101", "0110", "0111", "1000", "1001"};
    void separar(long _numero);
    void decimalABinario(uint8_t numeroDec);
public:
// decalracion de las funciones que voy a utilizar

    void update(long numeroEntero);
// declaracion de los constructores de mi clase
Multiplexacion(){}
Multiplexacion(int pina, int pinb, int pinc, int pind, int en0, int en1, int en2);
Multiplexacion(int pina, int pinb, int pinc, int pind, int en0, int en1, int en2, int en3);  // Declaración del constructor
Multiplexacion(int pina, int pinb, int pinc, int pind, int en0, int en1, int en2, int en3, int en4);  // Declaración del constructor
Multiplexacion(int pina, int pinb, int pinc, int pind, int en0, int en1, int en2, int en3, int en4, int en5);  // Declaración del constructor
};


#endif

