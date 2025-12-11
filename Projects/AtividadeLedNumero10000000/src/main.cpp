#include <Arduino.h>
#include <ArduinoJson.h>
#include <PubSubClient.h>
#include <WiFiClientSecure.h>
#include "INTERNET.h"
#include "Certificados.h"
#include <Adafruit_NeoPixel.h>
#include <Preferences.h>

const int mqtt_port = 8883;
const char *mqtt_id = "nvkrjnvkjreqrldjkvsae";
const char *mqtt_SUB = "Led/Esp32";

WiFiClientSecure espClient;
PubSubClient mqtt(espClient);
Adafruit_NeoPixel ledRGB(1, 48, NEO_GRB);
Preferences Prefs;

void Callback(char *topic, byte *payload, unsigned int lenght);
void conectaMQTT();

int corR = 0;
int corG = 0;
int corB = 0;
String EstadoLed = "OFF";

void setup()
{
    conectaWiFi();
    Serial.begin(9600);
    ledRGB.begin();
    ledRGB.setBrightness(250);

    espClient.setCACert(AWS_ROOT_CA);
    espClient.setCertificate(AWS_CERT);
    espClient.setPrivateKey(AWS_KEY);

    mqtt.setServer(AWS_BROKER, mqtt_port);
    mqtt.setCallback(Callback);

    Prefs.begin("WorkspaceRGB", false);
    corR = Prefs.getInt("R", 0);
    corG = Prefs.getInt("G", 0);
    corB = Prefs.getInt("B", 0);
    EstadoLed = Prefs.getString("EstadoLed", "OFF");
    Prefs.end();

    if (EstadoLed == "ON")
    {
        ledRGB.setPixelColor(0, ledRGB.Color(corR, corG, corB));
    }
    else
    {
        ledRGB.setPixelColor(0, ledRGB.Color(0, 0, 0));
    }
    ledRGB.show();
}
void loop()
{
    ReconectarWiFi();

    if (!mqtt.connected())
    {
        conectaMQTT();
    }

    mqtt.loop();
}

void Callback(char *topic, byte *payload, unsigned int lenght)
{
    String msg((char *)payload, lenght);
    Serial.printf("Mensagem recebida (topico: [%s]): %s \n\r", topic, msg.c_str());

    JsonDocument doc; // reserva memória
    DeserializationError error = deserializeJson(doc, msg);

    if (error)
    {
        Serial.print("Erro no JSON: ");
        Serial.println(error.c_str());
        return;
    }

    corR = doc["CorR"].as<int>();
    corG = doc["CorG"].as<int>();
    corB = doc["CorB"].as<int>();
    String EstadoLed = doc["Led"].as<String>();

    if (EstadoLed == "ON")
    {

        ledRGB.setPixelColor(0, ledRGB.Color(corR, corG, corB));
        ledRGB.show();
    }
    else if (EstadoLed == "OFF")
    {

        ledRGB.setPixelColor(0, ledRGB.Color(0, 0, 0));
        ledRGB.show();
    }
    else
    {
        Serial.print("Estado desconhecido");
    }

    Prefs.begin("WorkspaceRGB", false);
    Prefs.putInt("R", corR);
    Prefs.putInt("G", corG);
    Prefs.putInt("B", corB);
    Prefs.putString("EstadoLed", EstadoLed);
    Prefs.end();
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
