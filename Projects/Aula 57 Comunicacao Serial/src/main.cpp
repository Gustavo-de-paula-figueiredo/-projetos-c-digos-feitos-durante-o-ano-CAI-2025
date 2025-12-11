#include <Arduino.h>
#define pinLed 2

//?   VARIAVEIS
bool EstadoLed = false;
unsigned long tempoAtual = 0;
bool Piscaled = 0;
int velocidadePisca = 0;
void setup()
{
  Serial.begin(9600);
  pinMode(pinLed, OUTPUT);
}

void loop()
{

  tempoAtual = millis(); //*INICIA O MILLIS

  if (Serial.available()) //* VERIFICA SE TEM ALGO DENTRO DA SERIAL
  {
    String texto = Serial.readStringUntil('\n'); //*
    Serial.printf("texto digitado: %s\r\n", texto);

    if (texto.equals("liga"))
    {
      EstadoLed = true;
      Piscaled = false;
    }
    else if (texto.equals("desliga"))
    {
      EstadoLed = false;
      Piscaled = false;
    }

    else if (texto.equals("pisca"))
    {
      Piscaled = 1;
    }

    else if (texto.startsWith("Vel = "))
    {
      int tamanho = texto.length();
      String Extracao = texto.substring(6, tamanho);
      int numero = Extracao.toInt();
      velocidadePisca = numero;
      map(velocidadePisca, 0, 100, 1000, 50);
      
    }

    else
    {
      Serial.println("comando desconhecido");
    }
  }

  if (Piscaled == 1)
  {
    static unsigned long tempoAnterior = 0;
    if (tempoAtual - tempoAnterior >= velocidadePisca)
    {
      EstadoLed = !EstadoLed;
      tempoAnterior = tempoAtual;
    }
  }

  digitalWrite(pinLed, EstadoLed);
}

//? void loop()
//? {
//?   if (Serial.available())
//?   {
// ?    char caracter = Serial.read();
//?     Serial.printf("Letra: %c\n\r", caracter);
//?     if (caracter == 'a')
// ?    {
// ?      digitalWrite(pinLed, HIGH);
// ?    }

//  ?   else if (caracter == 'b')
// ?    {
// ?      digitalWrite(pinLed, LOW);
//  ?   }

//  ?    else if (caracter == 'c')
// ?    {
// ?      digitalWrite(pinLed, HIGH);
// ?    }
// ?  }
// ?}









