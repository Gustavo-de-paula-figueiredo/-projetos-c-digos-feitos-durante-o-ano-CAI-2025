#include <Arduino.h>

//! Funções
float CalculoHipotenusa(float cateto1, float cateto2);
float CalculoFahrenheit(float Graus);
float CalculoPolegadas(float milimetros);
float Calculomilimetros(float Polegadas);
float CalculoLarguraTV(float Polegadas, float Centimetros);
float CalculoDePolegadasParaCentimetros(float Polegadas);

float Resultado = 0;
float Resultado1 = 0;
float Resultado2 = 0;
float Resultado3 = 0;
float Resultado4 = 0;

void setup()
{
  Serial.begin(9600);
  Resultado = CalculoHipotenusa(8, 9);
  Resultado1 = CalculoFahrenheit(100);
  Resultado2 = CalculoPolegadas(50);
  Resultado3 = Calculomilimetros(55);
  Resultado4 = CalculoLarguraTV(50, 70);
  Serial.println(Resultado);
  Serial.println(Resultado1);
  Serial.println(Resultado2);
  Serial.println(Resultado3);
  Serial.println(Resultado4);
}

void loop()
{
}

float CalculoHipotenusa(float cateto1, float cateto2)
{

  float Somadoscatetos = cateto1 * cateto1 + cateto2 * cateto2;

  float Hipotenusa = sqrt(Somadoscatetos);
  return Hipotenusa;
}

float CalculoFahrenheit(float Graus)
{

  float Fahrenheit = Graus * 1.8 + 32;

  return Fahrenheit;
}

float CalculoPolegadas(float milimetros)
{

  float Polegadas = milimetros / 25.4;

  return Polegadas;
}

float Calculomilimetros(float Polegadas)
{

  float milimetros = Polegadas * 25.4;

  return milimetros;
}

float CalculoDePolegadasParaCentimetros(float Polegadas)
{

  float Centimetros = Polegadas * 2.54;

  return Centimetros;
}

float CalculoLarguraTV(float Polegadas, float Centimetros)
{

  float CentimetrosDaHipotenusa = CalculoDePolegadasParaCentimetros(Polegadas);
  float CatetoFaltando = CentimetrosDaHipotenusa * CentimetrosDaHipotenusa - Centimetros * Centimetros;
  CatetoFaltando = sqrt(CatetoFaltando);

  return CatetoFaltando;
}
