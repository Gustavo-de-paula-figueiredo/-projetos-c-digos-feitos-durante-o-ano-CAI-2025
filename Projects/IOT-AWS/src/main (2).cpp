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

#define LED 3
#define TEMPERATURA 4
#define PORTA 6
#define LUMINOSIDADE 1

const int mqtt_port = 8883;
const char *mqtt_id = "Gustavinho_do_Grau_tchola";
const char *mqtt_SUB = "esp32/luz";
const char *mqtt_PUB = "esp32/polvo";

WiFiClientSecure espClient;
PubSubClient mqtt(espClient);
Timezone Timelegal;
DHT dht(TEMPERATURA, DHT22);
Adafruit_NeoPixel ledRGB(1, 48, NEO_GRB);

void Callback(char *topic, byte *payload, unsigned int lenght);
void conectaMQTT();

void setup()
{
    conectaWiFi();
    Serial.begin(9600);
    dht.begin();

    espClient.setCACert(AWS_ROOT_CA);
    espClient.setCertificate(AWS_CERT);
    espClient.setPrivateKey(AWS_KEY);

    mqtt.setServer(AWS_BROKER, mqtt_port);
    mqtt.setCallback(Callback);

    pinMode(LED, OUTPUT);
    pinMode(PORTA, INPUT_PULLUP);
 Timelegal.setLocation("America/Sao_Paulo");
  waitForSync();
}

void loop()
{
    ReconectarWiFi();

    if (!mqtt.connected())
    {
        conectaMQTT();
    }

    mqtt.loop();

        float temperatura = 0;
        float luminosidade = 0;
        bool tampa = digitalRead(PORTA);
        luminosidade = analogRead(LUMINOSIDADE);
        float filtro = map(luminosidade, 0, 4095, 100, 0);
      

    static unsigned long tempo_pub = 0;
    unsigned long agora = millis();

    if (agora - tempo_pub > 1000)
    {  
        temperatura = dht.readTemperature();
        JsonDocument doc;
    

        doc["Luminosidade"] = filtro;
        doc["Temperatura"] = temperatura;
        doc["Tampa"] = tampa;
        doc["Timestamp"] = Timelegal.now();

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

    JsonDocument doc;  // reserva memória
    DeserializationError error = deserializeJson(doc, msg);

    if (error) {
        Serial.print("Erro no JSON: ");
        Serial.println(error.c_str());
        return;
    }

    String cor = doc["cor"].as<String>();

    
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
