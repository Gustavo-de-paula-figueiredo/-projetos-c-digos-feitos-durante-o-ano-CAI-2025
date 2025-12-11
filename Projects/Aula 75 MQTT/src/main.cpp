#include <Arduino.h>
#include "INTERNET.h"
#include "Led.h"
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <ezTime.h>
#include <DHT.h>

const char *mqtt_server = "test.mosquitto.org";
const int mqtt_door = 1883;
const char *mqtt_client_id = "Sally_face_Ainda_Nao_Acabou_5211523251^@&%!&$@%";
const char *mqtt_topic_sub = "senai134/mesa05/gustavo/espsub";
const char *mqtt_topic_pub = "senai134/mesa05/gustavo/esppub";

WiFiClient espClient;
PubSubClient client(espClient);
DHT dht(18, DHT22);
JsonDocument doc;
Timezone tempo;
Led ledVermelho(4);
Led ledVerde(5);
Led ledAmarelo(2);
bool estadoLed = 0;
bool Piscar = 0;
float velocidadedoledemHZ = 0;
bool momentoPiscar = 0;
void callback(char *, byte *, unsigned int);
void conectaMQTT();

void setup()
{
  pinMode(2, OUTPUT);
  Serial.begin(9600);
  dht.begin();
  conectaWiFi();
  tempo.setLocation("America/Sao_Paulo");
  waitForSync();
  client.setServer(mqtt_server, mqtt_door);
  client.setCallback(callback);
}

void loop()
{
  ledVermelho.update();
  ledAmarelo.update();
  ledVerde.update();
  ReconectarWiFi();
  if (!client.connected())
  {
    conectaMQTT();
  }
  client.loop();
  static unsigned long tempoAnterior = 0;
  unsigned long tempoAtual = millis();

  doc["temperatura"] = dht.readTemperature();
  doc["umidade"] = dht.readHumidity();
  doc["timetemp"] = tempo.now();

  String payload;
  serializeJson(doc, payload);
  if (tempoAtual - tempoAnterior > 2000)
  {
    client.publish(mqtt_topic_pub, payload.c_str());
    tempoAnterior = tempoAtual;
  }
}

void callback(char *topic, byte *payload, unsigned int tamanho)
{

  Serial.print("Mensagem recebida em ");
  Serial.print(topic);
  Serial.print(": ");

  String mensagem = "";
  for (int i = 0; i < tamanho; i++)
  {
    char c = (char)payload[i];
    mensagem += c;
  }
  Serial.println(mensagem);

  DeserializationError erro = deserializeJson(doc, mensagem);

  if (erro)
  {
    Serial.printf("Erro %s no formato json", erro.f_str());
  }
  else
  {
    if (!doc["velocidade"].isNull())
    {
      velocidadedoledemHZ = doc["velocidade"];
    }

    if (!doc["estadoLed"].isNull())
    {
      int AcaoDoLed = doc["estadoLed"];

      switch (AcaoDoLed)
      {
      case 0:
        ledVermelho.desligar();
        ledAmarelo.desligar();
        ledVerde.desligar();
        momentoPiscar = 0;
        break;

      case 1:
        ledVermelho.ligar();
        ledAmarelo.ligar();
        ledVerde.ligar();
        momentoPiscar = 0;
        break;

      case 2:
        momentoPiscar = 1;
        break;

      default:
        Serial.print("Moço(a) nao posso fazer nada ;-;");
        break;
      }
    }

    if (momentoPiscar == 1)
    {
      ledVermelho.piscar(velocidadedoledemHZ);
      ledVerde.piscar(velocidadedoledemHZ);
      ledAmarelo.piscar(velocidadedoledemHZ);

      momentoPiscar = 0;
    }
  }
}

void conectaMQTT()
{
  while (!client.connected())
  {
    Serial.println("CONECTANDO");

    if (client.connect(mqtt_client_id))
    {
      Serial.println("CONECTADO!");
      client.subscribe(mqtt_topic_sub);
    }
    else
    {
      Serial.print("falha, rc=");
      Serial.print(client.state());
      Serial.println("TENTANDO DENOVO");
      delay(5000);
    }
  }
}