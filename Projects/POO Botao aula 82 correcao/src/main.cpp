#include <Arduino.h>
#include "BotaoBR.h"

BouncerBR BotaoTeste(0);
void setup()
{
Serial.begin(9600);
BotaoTeste.begin();
}

void loop()
{
  BotaoTeste.atualizacao();
if(BotaoTeste.pressionado())
{
  Serial.println("Botao apertado");
}
  if(BotaoTeste.solto())
  {
    Serial.printf("O botao ficou pressionado %.02f segundos\n\r", BotaoTeste.duracaoUltimoEstado()/1000.0);
  }
}
