#ifndef LED_H
#define LED_H

#include <Arduino.h>

class Led
{
    private: //?Caracteristicas
   int pino;
   bool estadoLed;
   bool modoPiscar = false;
   unsigned long ultimaTroca = 0;
   unsigned long intervalo = 0;

    public://? Metodos
    Led(int pin); //? Metodo construtor tem o mesmo nome da classe

    void ligar();
    void desligar();
    void inverter();
    void piscar(float frequencia);
    void update();

    int getPino();
    int getIntervalo();

};



#endif