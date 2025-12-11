#include <Arduino.h>
#define pinLedVermelho 5
#define pinLedVerde 4
#define pinAmareloSetaEsquerda 18
#define pinAmareloSetaDireito 19

void setup()
{
  pinMode(pinLedVermelho, OUTPUT);
  pinMode(pinLedVerde, OUTPUT);
  pinMode(pinAmareloSetaEsquerda, OUTPUT);
  pinMode(pinAmareloSetaDireito, OUTPUT);
}

void loop()
{

  //* VARIAVEIS DO LED
  static int IntensidadeBotaoVerde = 0;
  static bool estadoLedAmareloEsquerda = 0;
  static bool estadoLedAmareloDireito = 0;
  static bool estadoLedVermelho = 0;

  //* VARIAVEIS DO BOTÃO
  static bool estadoBotaoA = 0;
  static bool estadoAnteriorBotaoA = 0;

  static bool estadoBotaoB = 0;
  static bool estadoAnteriorBotaoB = 0;

  static bool estadoBotaoC = 0;
  static bool estadoAnteriorBotaoC = 0;

  static bool estadoBotaoD = 0;
  static bool estadoAnteriorBotaoD = 0;

  static bool estadoBotaoE = 0;
  static bool estadoAnteriorBotaoE = 0;

  static bool estadoBotaoF = 0;
  static bool estadoAnteriorBotaoF = 0;

  //*TRATAMENTO DO TEMPO
  static unsigned long tempoAnterior = 0;
  unsigned long tempoAtual = millis();

  if (estadoBotaoA == true)
  {
    if (IntensidadeBotaoVerde <= 100)
    {
      IntensidadeBotaoVerde += 10;
    }
  }

  if (estadoBotaoB == true)
  {
    if (IntensidadeBotaoVerde >= 0)
    {
      IntensidadeBotaoVerde -= 10;
    }
  }

  if (estadoBotaoE == true)
  {
    estadoLedAmareloDireito = !estadoLedAmareloDireito;
  }

  if (estadoBotaoF == true)
  {
    estadoLedAmareloEsquerda = !estadoLedAmareloEsquerda;
  }

  if (estadoBotaoC == 1 && estadoBotaoD == 1)
  {
    if (tempoAtual - tempoAnterior >= 500)
    {
      estadoLedVermelho = !estadoLedVermelho;
      tempoAnterior = tempoAtual;
    }
  }
    analogWrite(pinLedVerde, IntensidadeBotaoVerde * 2.55);
    digitalWrite(pinAmareloSetaDireito, estadoLedAmareloDireito);
    digitalWrite(pinAmareloSetaEsquerda, estadoLedAmareloEsquerda);
    digitalWrite(pinLedVermelho, estadoLedVermelho);
  }
