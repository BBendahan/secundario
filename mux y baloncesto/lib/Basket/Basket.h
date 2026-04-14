
#ifndef Basket_h
#define Basket_h
#include <Arduino.h>
// esta libreria cumple la funcion de contabilizar los puntos de un equipo de basket

class Basket {
// declaracion de las partes privadas de mi codigo, en este caso mis atributos
private:
    int puntos;
    int puntosSimples;
    int puntosDobles;
    int puntosTriples;
    int ultimaSuma = 0; 
public:

    // declaracion de los constructores de mi clase


// decalracion de las funciones que voy a utilizar
    void deshacer();
    void reset();
    void libre();
    void  doble();
    void triple();
    int nLibres();
    int nDobles();
    int nTriples();
    int marcador();
    Basket();
};
#endif

