#include <Arduino.h>
#include <Multiplexacion.h>
  /*
  ACTIVIDAD 24/05
  Titulo de Trabajo: A ahorrar pines
  Nombre: Benjamin Bendahan

 Consigna: Diseñar una solución eficiente para controlar múltiples displays de 7
  segmentos utilizando un número limitado de pines de salida del microcontrolador.
  Desarrollar una clase en C++ llamada "Multiplexación" que encapsule el
  proceso de control de los displays y guardarla como librería para facilitar
  la reutilización del código en diferentes proyectos

  Modificaciones:
  //2024: Creacion de la clase  
  //2024: declaracion de todas las funciones 
  //2024: error y perdida de toda la clase
  //2024: realizado de nuevo lo borrado 
  /2024: Arreglo de los errores del sistema
  
*/
// creo mi objeto por medio del constructor
Multiplexacion Facha=Multiplexacion();   
void setup()
{

// LLamo al constructor en el setup para incializar los definir e inicializar pines 
Facha = Multiplexacion(10, 11, 12, 13, 4, 5, 6, 7, 8, 9);
}

void loop()
{
Facha.update(123456);
}
 

