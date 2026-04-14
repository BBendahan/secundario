#include "Basket.h"
// realizacion de las funciones de mis 4 constructores

Basket::Basket() {}

// definicion de todas las funciones 
void Basket::deshacer()
{
    puntos = puntos - ultimaSuma;
}
void Basket::reset()
{
    puntos = 0;
    puntosSimples = 0;
    puntosDobles = 0;
    puntosTriples = 0;
}
void Basket::libre()
{
    puntos = puntos + 1;
    ultimaSuma = 1;
    puntosSimples = puntosSimples + 1;
}
void Basket::doble()
{
    puntos = puntos + 2;
    ultimaSuma = 2;
    puntosDobles = puntosDobles + 1;
}
void Basket::triple()
{

    puntos = puntos + 3;
    ultimaSuma = 3;
    puntosSimples = puntosTriples + 1;
}
int Basket::nLibres()
{

    return puntosSimples;
}
int Basket::nDobles()
{

    return puntosDobles;
}
int Basket::nTriples()
{

    return puntosTriples;
}
int Basket::marcador()
{

    return puntos;
}
