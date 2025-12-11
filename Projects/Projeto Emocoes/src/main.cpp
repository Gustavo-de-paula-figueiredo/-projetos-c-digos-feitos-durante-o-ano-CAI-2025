#include <Arduino.h>
#include <ArduinoJson.h>
#include <PubSubClient.h>
#include <WiFiClientSecure.h>
#include "INTERNET.h"
#include "Certificados.h"
#include <Adafruit_NeoPixel.h>
#include <ezTime.h>
#include <LiquidCrystal_I2C.h>
#include <Bounce2.h>

const int mqtt_port = 8883;
const char *mqtt_id = "Gustavo";
const char *mqtt_SUB = "senai134/mesa5X/comandos";
const char *mqtt_PUB = "senai134/mesa5X/sensores";

#define pinBotao1 2
#define pinBotao2 31
#define pinBotao3 45
#define pinLED 48

int emocoes = 0;

WiFiClientSecure espClient;
PubSubClient mqtt(espClient);
Adafruit_NeoPixel ledRGB(1, pinLED, NEO_GRB + NEO_KHZ800);
JsonDocument doc;
Timezone tempo;
LiquidCrystal_I2C lcd(0x27, 20, 4);
Bounce botao1 = Bounce();
Bounce botao2 = Bounce();
Bounce botao3 = Bounce();
void desligarLED();
void setCorLED(uint8_t r, uint8_t g, uint8_t b);
void atualizarDisplay();

int posicao = 0;
bool mensagemAtiva = false;
unsigned long tempoMensagem = 0;
String mensagemTexto = "";

byte iconeAjuda[] = {
    B00000,
    B00100,
    B01110,
    B01110,
    B01110,
    B11111,
    B00000,
    B00100};

byte iconeSede[] = {
    B00110,
    B00100,
    B11111,
    B11111,
    B11111,
    B11111,
    B11111,
    B11111};

byte iconeFome[] = {
    B00000,
    B00000,
    B11011,
    B10101,
    B10001,
    B01010,
    B00100,
    B00000};

byte iconeCrise[] = {
    B00000,
    B00000,
    B01110,
    B11111,
    B10101,
    B11111,
    B01110,
    B00000};

int r = 255;
int g = 0;
int b = 255;

void Callback(char *topic, byte *payload, unsigned int lenght);
void conectaMQTT();

void setup()
{
    conectaWiFi();
    lcd.init();
    lcd.backlight();

    pinMode(pinBotao1, INPUT_PULLUP);
    pinMode(pinBotao2, INPUT_PULLUP);
    pinMode(pinBotao3, INPUT_PULLUP);

    botao1.attach(pinBotao1);
    botao1.interval(10);
    botao2.attach(pinBotao2);
    botao2.interval(10);
    botao3.attach(pinBotao3);
    botao3.interval(10);

    lcd.createChar(0, iconeAjuda);
    lcd.createChar(1, iconeSede);
    lcd.createChar(2, iconeFome);
    lcd.createChar(3, iconeCrise);

    ledRGB.begin();
    ledRGB.show();

    lcd.clear();
    atualizarDisplay();

    espClient.setCACert(AWS_ROOT_CA);
    espClient.setCertificate(AWS_CERT);
    espClient.setPrivateKey(AWS_KEY);
    tempo.setLocation("America/Sao_Paulo");
    waitForSync();
    mqtt.setServer(AWS_BROKER, mqtt_port);
    mqtt.setCallback(Callback);
}

void loop()
{
    botao1.update();
    botao2.update();
    botao3.update();

    ReconectarWiFi();

    if (!mqtt.connected())
    {
        conectaMQTT();
    }
    mqtt.loop();

    if (mensagemAtiva && millis() - tempoMensagem >= 2000)
    {
        mensagemAtiva = false;
        lcd.clear();
        atualizarDisplay();
        desligarLED();
        return;
    }

    if (botao1.fell())
    {
        posicao = max(0, posicao - 1);
        atualizarDisplay();
    }

    if (botao2.fell())
    {
        posicao = min(3, posicao + 1);
        atualizarDisplay();
    }

    if (botao3.fell())
    {
        switch (posicao)
        {
        case 0:
            mensagemTexto = "Mensagem enviada!";
            setCorLED(255, 128, 0);
            break;
        case 1:
            mensagemTexto = "Mensagem enviada!";
            setCorLED(0, 255, 0);
            break;
        case 2:
            mensagemTexto = "Ajuda enviada!";
            setCorLED(255, 0, 0);
            break;
        case 3:
            mensagemTexto = "Ajuda enviada!";
            setCorLED(128, 0, 128);
            break;
        }
        lcd.clear();
        lcd.setCursor(0, 1);
        lcd.print(mensagemTexto);
        tempoMensagem = millis();
        mensagemAtiva = true;
    }
    static unsigned long tempo_pub = 0;
    unsigned long agora = millis();

    if (botao3.fell())
    {
        doc["timeestemp"] = tempo.now();

        switch (posicao)
        {
        case 0:
            doc["emocoes"] = "fome"; // ele segue a posicões
            break;
        case 1:
            doc["emocoes"] = "sede"; // ele segue a posicões
            break;
        case 2:
            doc["emocoes"] = "Crise"; // ele segue a posicões
            break;
        case 3:
            doc["emocoes"] = "Ajuda"; // ele segue a posicões
            break;
        default:
            break;
        }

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

    DeserializationError erro = deserializeJson(doc, msg);

    if (!erro)
    {

        if (!doc["emocoes"].isNull())
        {
            // String textoLcd = doc["emocoes"];
        }
    }
    else
    {
        Serial.printf("Erro %s no formato json", erro.f_str());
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
void atualizarDisplay()
{
    const char *textos[4] = {"FOME", "SEDE", "CRISE", "AJUDA"};

    for (int i = 0; i < 4; i++)
    {
        lcd.setCursor(0, i);
        lcd.print(i == posicao ? "> " : "  ");
        lcd.print(textos[i]);
        lcd.print(i < 2 ? "  " : " ");

        if (i == 0)
            lcd.write(byte(2));
        if (i == 1)
            lcd.write(byte(1));
        if (i == 2)
            lcd.write(byte(3));
        if (i == 3)
            lcd.write(byte(0));
    }
}

void setCorLED(uint8_t r, uint8_t g, uint8_t b)
{
    ledRGB.setPixelColor(0, ledRGB.Color(r, g, b));
    ledRGB.show();
}

void desligarLED()
{
    ledRGB.setPixelColor(0, 0);
    ledRGB.show();
}