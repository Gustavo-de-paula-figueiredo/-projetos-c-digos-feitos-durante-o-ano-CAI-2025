#include <Arduino.h>

//* DEFINES

#define BotaoA 13
#define BotaoB 12
#define BotaoC 14
#define BotaoD 27
#define BotaoE 26
#define BotaoF 25
#define BotaoK 33
#define pinX 32
#define pinY 35

//* VARIAVEIS

//* CHAMAR BIBLIOTECAS

void setup()
{

  Serial.begin(9600);
  pinMode(BotaoA, INPUT);
  pinMode(BotaoB, INPUT);
  pinMode(BotaoC, INPUT);
  pinMode(BotaoD, INPUT);
  pinMode(BotaoE, INPUT);
  pinMode(BotaoF, INPUT);
  pinMode(BotaoK, INPUT);
}

void loop()
{
  Serial.printf("A: %d\n\r", digitalRead(BotaoA));
  Serial.printf("B: %d\n\r", digitalRead(BotaoB));
  Serial.printf("C: %d\n\r", digitalRead(BotaoC));
  Serial.printf("D: %d\n\r", digitalRead(BotaoD));
  Serial.printf("E: %d\n\r", digitalRead(BotaoE));
  Serial.printf("F: %d\n\r", digitalRead(BotaoF));
  Serial.printf("K: %d\n\r", digitalRead(BotaoK));
  Serial.printf("X: %d\n\r", analogRead(pinX));
  Serial.printf("Y: %d\n\r", analogRead(pinY));
  Serial.println("=======================================================");
  delay(1000);
}
