#ifndef BOUNCEBR_H
#define BOUNCEBR_H

#include <Arduino.h>

class BouncerBR
{
private:
int pino;

   bool afterStates = 0;
   bool ButtonStates = 0;
   unsigned long timeChanged = 0;
   bool finalAction = 1;
   bool modoPressionado = 0;




public:
BouncerBR(int pin);//? construtor

bool Clicado();
bool Segurado();
void Atualizacao();


};

#endif