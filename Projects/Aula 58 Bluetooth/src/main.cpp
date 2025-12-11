#include <Arduino.h>
#include <BluetoothSerial.h>

BluetoothSerial BT;

unsigned long tempoAtual = 0;
bool Piscaled = 0;
int velocidadePisca = 0;

#define pinLed 2

void setup()
{
  pinMode(pinLed, OUTPUT);

  BT.begin("ESPGustavoP");
}

void loop()
{

tempoAtual = millis();

  static bool estadoLed = 0;

  if (BT.available()) //* VERIFICA SE TEM ALGO DENTRO DA SERIAL
  {
    String texto = BT.readStringUntil('\n');
    texto.trim();

    if (texto.equals("liga"))
    {
      estadoLed = true;
      Piscaled = 0;
    }
    else if (texto.equals("desliga"))
    {
      estadoLed = false;
      Piscaled = 0;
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
      velocidadePisca = velocidadePisca;
    }
  }

  if (Piscaled == 1)
  {
    static unsigned long tempoAnterior = 0;
    if (tempoAtual - tempoAnterior >= velocidadePisca)
    {
      estadoLed = !estadoLed;
      tempoAnterior = tempoAtual;
    }
  }

  digitalWrite(pinLed, estadoLed);
}