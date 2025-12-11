#include <Arduino.h>
#include <BluetoothSerial.h>

uint8_t endSlave[] = {0x08, 0x3A, 0xF2, 0x8F, 0x81, 0x82};

BluetoothSerial BT;

void setup()
{
  Serial.begin(9600);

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