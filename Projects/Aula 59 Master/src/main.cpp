#include <Arduino.h>
#include <BluetoothSerial.h>

#define pinLed 2

uint8_t endSlave[] = {0x84, 0xCC, 0xA8, 0x5E, 0xB1, 0x3E};

BluetoothSerial BT;

bool Piscaled = 0;
int velocidadePisca = 0;
bool estadoLed = 0;

unsigned long tempoAnterior = 0;

void setup()
{
  Serial.begin(9600);

  pinMode(pinLed, OUTPUT);

  //!                           ↓ INDICA que é MASTER
  if (BT.begin("EspGustavoP", true)) //*Inicia o Blue
  {
    Serial.println("Funcionou");
  }
  else
  {
    Serial.println("Flopou");
  }

  if (BT.connect(endSlave)) //* Conecta o esp no outro
  {
    Serial.println("CONECTOU");
  }
  else
  {
    Serial.println("xiii deu não");
  }
}

void loop()
{

  unsigned long tempoAtual = millis();

  if (Serial.available()) //* VERIFICA SE TEM ALGO DENTRO DA SERIAL
  {
    String textoEnviar = Serial.readStringUntil('\n');
    textoEnviar.trim();
    BT.println(textoEnviar); //*Envia a mensagem
  }

  if (BT.available()) //* VERIFICA SE TEM ALGO DENTRO DA SERIAL
  {
    String textorecebido = BT.readStringUntil('\n');
    textorecebido.trim();
    Serial.println("Mensagem Recebida " + textorecebido);

    if (textorecebido.equals("liga"))
    {
      estadoLed = 1;
      Piscaled = 0;
    }
    else if (textorecebido.equals("desliga"))
    {
      estadoLed = 0;
      Piscaled = 0;
    }

    else if (textorecebido.equals("pisca"))
    {
      Piscaled = 1;
    }
  }

  if (Piscaled == 1)
  {

    if (tempoAtual - tempoAnterior > 500)
    {
      estadoLed = !estadoLed;
      tempoAnterior = tempoAtual;
    }
  }

  digitalWrite(pinLed, estadoLed);
}
