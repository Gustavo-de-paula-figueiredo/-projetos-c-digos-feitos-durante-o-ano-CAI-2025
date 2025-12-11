#include <Arduino.h>
#include <BluetoothSerial.h>

BluetoothSerial BT;

void setup()
{
  BT.begin("SLAVE")
}

void loop()
{
}
