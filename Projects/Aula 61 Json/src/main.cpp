#include <Arduino.h>
#include <ArduinoJson.h>
#include <Bounce2.h>

#define pinBotaoBoot 0

JsonDocument doc;
Bounce BotaoBoot = Bounce();

void setup()
{
  Serial.begin(9600);
  BotaoBoot.attach(pinBotaoBoot, INPUT_PULLUP);
  randomSeed(analogRead(5));
}

void loop()
{
  BotaoBoot.update();

  static int contagem = 0;

  if (BotaoBoot.fell())
  {
    contagem++;
  }

  char* estados[] = {"ok", "alerta", "erro"};

  float temperatura = random(200, 350) / 10.0;
  int umidade = random(40, 80);
  int opcoes = random(0, 3);

  doc["temperatura"] = temperatura;
  doc["umidade"] = umidade;
  doc["estado"] = estados[opcoes];
  doc["pressionamentos"] = contagem;

  unsigned long tempoAtual = millis();
  static unsigned long tempoInicial = 0;

  if (tempoAtual - tempoInicial > 5000)
  {
    serializeJson(doc, Serial);
    Serial.println(" ");
    tempoInicial = tempoAtual;
  }
}
