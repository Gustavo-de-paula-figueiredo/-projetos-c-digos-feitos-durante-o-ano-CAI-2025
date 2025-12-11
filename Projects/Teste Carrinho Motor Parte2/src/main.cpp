#include <Arduino.h>
#define m0Dir 14
#define m0Esq 13
#define m1Dir 10
#define m1Esq 46
#define m2Dir 3
#define m2Esq 18
#define m3Dir 12
#define m3Esq 11

#define Canal0 0 // Motor 1
#define frequenciaPWM 20000
#define resolucaoPWM 8

const uint8_t pinMotor[4][2] = {
    {m0Esq, m0Dir},
    {m1Esq, m1Dir},
    {m2Esq, m2Dir},
    {m3Esq, m3Dir}

};

const uint8_t chMotor[4][2] = {
    {0, 1},
    {2, 3},
    {4, 5},
    {6, 7}

};

uint8_t velocidade(uint8_t valor);

void setup()
{
   Serial.begin(9600);
  for (int i = 0; i < 4; i++)
  {
    for (int j = 0; j < 2; j++)
    {
      pinMode(pinMotor[i][j], OUTPUT);
      ledcSetup(chMotor[i][j], frequenciaPWM, resolucaoPWM);
      ledcAttachPin(pinMotor[i][j], chMotor[i][j]);
    }
  }
 

}

void loop()
{


}

uint8_t velocidade(uint8_t valor)
{
  return valor != 0 ? map(valor, 0, 100, 150, 255) : 0;
}

