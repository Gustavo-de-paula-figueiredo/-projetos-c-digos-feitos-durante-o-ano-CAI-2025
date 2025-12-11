#include <Arduino.h>
#define pinLed 5
#define pinButton 4

int tabuada = 0;

void setup()
{
  pinMode(pinLed, OUTPUT);
  pinMode(pinButton, INPUT_PULLUP);
  Serial.begin(9600);
  for (int c = 0; c < 11; c++)
  {
    for (int i = 0; i < 11; i++)
    {
      Serial.print(c);
      Serial.print(" x ");
      Serial.print(i);
      Serial.print(" = ");
      Serial.println(i * c);
    }
    Serial.println("                  ");
  }
}

void loop()
{
  digitalWrite(pinLed, HIGH);
  delay(500);
   digitalWrite(pinLed, LOW);
   delay(500);
}
