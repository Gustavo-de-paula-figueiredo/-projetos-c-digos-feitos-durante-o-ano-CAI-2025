#include <Arduino.h>
#include "BounceBR.h"


BouncerBR Teste(0);

bool Click = Teste.Clicado();
void setup()
{
  Serial.begin(9600);
}

void loop()
{
Teste.Atualizacao();

 if(Teste.Segurado() == 1 && Teste.Clicado() == 0)
}
