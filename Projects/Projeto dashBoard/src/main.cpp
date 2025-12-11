#include <Arduino.h>
#include <ArduinoJson.h>
#include <PubSubClient.h>
#include <WiFiClientSecure.h>
#include "INTERNET.h"
#include "Certificados.h"
#include <Adafruit_NeoPixel.h>
#include <Bounce2.h>
#include <DHT.h>
#include <ezTime.h>

const int mqtt_port = 8883;
const char *mqtt_id = "Gustavinho_do_Grau_tchola";
const char *mqtt_SUB = "esp32/polvo";
const char *mqtt_PUB = "esp32/polvo";

WiFiClientSecure espClient;
PubSubClient mqtt(espClient);
timezone Timelegal;


void Callback(char *topic, byte *payload, unsigned int lenght);
void conectaMQTT();

void setup()
{
    conectaWiFi();
    Serial.begin(9600);

    espClient.setCACert(AWS_ROOT_CA);
    espClient.setCertificate(AWS_CERT);
    espClient.setPrivateKey(AWS_KEY);

    mqtt.setServer(AWS_BROKER, mqtt_port);
    mqtt.setCallback(Callback);

    pinMode(45, OUTPUT);

}

void loop()
{
    ReconectarWiFi();

    if (!mqtt.connected())
    {
        conectaMQTT();
    }

    mqtt.loop();

    digitalWrite(45, HIGH);

    static unsigned long tempo_pub = 0;
    unsigned long agora = millis();

    if (agora - tempo_pub > 2000)
    {
        JsonDocument doc;


        doc["msg"] = "Bomdia";
        

        String mensagem;
        serializeJson(doc, mensagem);
        mqtt.publish(mqtt_PUB, mensagem.c_str());
        tempo_pub = agora;
    }
}

void Callback(char *topic, byte *payload, unsigned int lenght)
{
    String msg((char *)payload, lenght);
    Serial.printf("Mensagem recebida (topico: [%s]): %s \n\r", topic, msg.c_str());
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
