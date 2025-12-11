#include <Arduino.h>
#define m0Dir 14
#define m0Esq 13
#define m1Dir 10
#define m1Esq 46
#define m2Dir 3
#define m2Esq 18
#define m3Dir 12
#define m3Esq 11

#define Canal0 0 // Motor 1
#define frequenciaPWM 20000
#define resolucaoPWM 8

void setup()
{
    Serial.begin(9600);
    pinMode(m1Dir, OUTPUT);
    pinMode(m1Dir, OUTPUT);


    ledcSetup(Canal0, frequenciaPWM, resolucaoPWM);
    ledcAttachPin(m1Dir, Canal0);
}

void loop()
{
    for (int i = 150; i <= 250; i = i + 10)
    {
        ledcWrite(Canal0, i);
        Serial.printf("Velocidade em %d \n", i);
        delay(3000);
    }
}