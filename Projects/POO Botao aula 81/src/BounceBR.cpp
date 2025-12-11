#include "BounceBR.h"


BouncerBR::BouncerBR(int pin)
{
    pino = pin; 
     afterStates = true;
    pinMode(pino, INPUT_PULLUP);
   
}

bool BouncerBR::Segurado()
{
  if(!ButtonStates)
 {
  modoPressionado = 1;
 }
 else
 {
  modoPressionado = 0;
 }

 return modoPressionado;
}

bool BouncerBR::Clicado()
{
  if(ButtonStates != afterStates)
  
}

void BouncerBR::Atualizacao()
{
  ButtonStates = digitalRead(pino);
  unsigned long timeNow = millis();

 if (ButtonStates != afterStates) //* Detecta mudança no Botão
  {
    timeChanged = timeNow; //* Atualiza o tempo da ultima mudança
  }
 
  if (timeNow - timeChanged > 50) //*Verifica se o tempo se manteve estavel tempo suficienta 
  {
    if (ButtonStates != finalAction)//*Verifica se a informação é a primeira vez sendo executada
    {
      finalAction = ButtonStates;//* Atualiza o estado já processecado para evitar repetições
    }
  }
  afterStates = ButtonStates;
  
}

