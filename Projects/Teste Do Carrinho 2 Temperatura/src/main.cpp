#include <Arduino.h>
#include <Adafruit_MCP23X17.h>
#include <Adafruit_ADS1X15.h>
#include <ArduinoJson.h>
#include <PubSubClient.h>
#include <WiFiClientSecure.h>
#include "INTERNET.h"
#include "Certificados.h"

//-----Objeto-----
bool EstadoSetaE = 0;
bool EstadoSetaD = 0;
bool EstadoFarol = 0;
bool EstadoLanterna = 0;

Adafruit_MCP23X17 mcp;
Adafruit_ADS1115 ads;
WiFiClientSecure espClient;
PubSubClient mqtt(espClient);


const int mqtt_port = 8883;
const char *mqtt_id = "brigwrluihvtrsdrtgyugou";
const char *mqtt_PUB = "Temperatura/esp32";
const char *mqtt_SUB = "Temperatura/esp32";

void conectaMQTT();

void setup()
{
  conectaWiFi();
  Serial.begin(9600);
  ads.begin();
  espClient.setCACert(AWS_ROOT_CA);
  espClient.setCertificate(AWS_CERT);
  espClient.setPrivateKey(AWS_KEY);
  mqtt.setServer(AWS_BROKER, mqtt_port);

  mcp.begin_I2C();
  mcp.pinMode(10, OUTPUT);
  mcp.pinMode(11, OUTPUT);
  mcp.pinMode(12, OUTPUT);
  mcp.pinMode(13, OUTPUT);
  mcp.pinMode(14, OUTPUT);
  mcp.pinMode(15, OUTPUT);
}

void loop()
{
  ReconectarWiFi();

  if (!mqtt.connected())
  {
    conectaMQTT();
  }

  mqtt.loop();

  static unsigned long tempoSetaDireito = 0;
  unsigned long agoraSetaDireito = millis();
  if (agoraSetaDireito - tempoSetaDireito > 2000)
  {
    mcp.digitalWrite(10, EstadoSetaD);
    EstadoSetaD = !EstadoSetaD;
    tempoSetaDireito = agoraSetaDireito;
  }

  static unsigned long tempoSetaEsquerda = 0;
  unsigned long agoraSetaEsquerda = millis();
  if (agoraSetaEsquerda - tempoSetaEsquerda > 6000)
  {
    mcp.digitalWrite(13, EstadoSetaE);
    EstadoSetaE = !EstadoSetaE;
  }
  tempoSetaEsquerda = agoraSetaEsquerda;

  static unsigned long tempoFarol = 0;
  unsigned long agoraFarol = millis();
  if (agoraFarol - tempoFarol > 4000)
  {

    mcp.digitalWrite(11, EstadoFarol);
    mcp.digitalWrite(12, EstadoFarol);
    EstadoFarol = !EstadoFarol;
    tempoFarol = agoraFarol;
  }

  static unsigned long tempoLanterna = 0;
  unsigned long agoraLanterna = millis();
  if (agoraLanterna - tempoLanterna > 7000)
  {

    mcp.digitalWrite(14, EstadoLanterna);
    mcp.digitalWrite(15, EstadoLanterna);
    EstadoLanterna = !EstadoLanterna;
    tempoLanterna = agoraLanterna;
  }

  static unsigned long tempo_pub = 0;
  unsigned long agora = millis();

  if (agora - tempo_pub > 1000)
  {
    JsonDocument doc;
    int leitura = ads.readADC_SingleEnded(0);
    int tempC = leitura * 0.01875;


/*----------Colocar seus jasons para receber----------*/
         // EX: doc["Temperatura"] = tempC; //


    String mensagem;
    serializeJson(doc, mensagem);
    mqtt.publish(mqtt_PUB, mensagem.c_str());
    tempo_pub = agora;
  }
}
void conectaMQTT()
{
  while (!mqtt.connected())
  {
    Serial.println("CONECTANDO AO AWS IoT Core...");

    if (mqtt.connect(mqtt_id))
    {
      Serial.println("CONECTADO!");
      mqtt.subscribe(mqtt_SUB);
    }
    else
    {
      Serial.print("falha, rc=");
      Serial.print(mqtt.state());
      Serial.println("TENTANDO DENOVO");
      delay(5000);
    }
  }
}
