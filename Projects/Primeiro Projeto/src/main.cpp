#include <Arduino.h>

#define pinLed 2
#define Button 4

void setup()
{
  pinMode(Button, INPUT_PULLUP);
  pinMode(pinLed, OUTPUT);
  Serial.begin(9600);
}
void loop()
{
  bool ButtonStates = digitalRead(Button);
  static bool afterStates = 0;

  static unsigned long timeChanged = 0;
  unsigned long timeNow = millis();
  static bool finalAction = 1;

  //! INICIA O TRATAMENTO DE RUIDO DO BOTÃO

  if (ButtonStates != afterStates) //* Detecta mudança no Botão
  {
    timeChanged = timeNow; //* Atualiza o tempo da ultima mudança
  }
 
  if (timeNow - timeChanged > 50) //*Verifica se o tempo se manteve estavel tempo suficienta 
  {
    if (ButtonStates != finalAction)//*Verifica se a informação é a primeira vez sendo executada
    {
      finalAction = ButtonStates;//* Atualiza o estado já processecado para evitar repetições
      if (ButtonStates == 0)
      {
        count++;
        digitalWrite(pinLed, HIGH);
        Serial.println(count);
      }
      else
      {
        digitalWrite(pinLed, LOW);
      }
    }
  }
  afterStates = ButtonStates;
}