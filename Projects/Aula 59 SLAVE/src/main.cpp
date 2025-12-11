#include <Arduino.h>
#include <BluetoothSerial.h>

BluetoothSerial BT;

void setup()
{
  Serial.begin(9600);

  
  if (BT.begin("EspSlaveGustavoP")) //*Inicia o Blue
  {
    Serial.println("Funcionou");
  }
  else
  {
    Serial.println("Flopou");
  }

}

void loop()
{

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
  }
}
