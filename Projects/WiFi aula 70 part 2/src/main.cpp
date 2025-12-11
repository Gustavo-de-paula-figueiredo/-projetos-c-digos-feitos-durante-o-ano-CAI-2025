#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <LiquidCrystal_I2C.h>
#include <ezTime.h>

//? REDE PARA SE CONECTAR
const char *SSID = "SALA 10";   //* Nome da rede
const char *SENHA = "info@134"; //*Senha da rede

//? CONSTANTE DE TEMPO
const unsigned long tempodeconexao = 15000;
const unsigned long tempodereconexao = 5000;

//?INSTANCIAS DE OBJETOS
WiFiUDP ntpUDP;
LiquidCrystal_I2C lcd(0x27, 20, 4);
Timezone tempo;
//? PROTOTIPAR FUNÇÕES
void conectaWiFi(void);
void ReconectarWiFi(void);

void setup()
{
  Serial.begin(9600);
  conectaWiFi();
  tempo.setLocation("America/Sao_Paulo");
  lcd.init();
  lcd.backlight();
}

void loop()
{
  ReconectarWiFi();
Serial.println(tempo.day());                  //* DIA
Serial.println(tempo.month());                //* MÊS
Serial.println(tempo.year());                 //* ANO
Serial.println(tempo.hour());                 //* HORAS
Serial.println(tempo.minute());               //* MINUTOS
Serial.println(tempo.second());               //* SEGUNDOS
Serial.println(tempo.hourFormat12());         //* HORA (12H)
Serial.println(tempo.now());                  //* EPOCH TIME SEGUNDOS QUANTOS SEGUNDOS DESDE 01/01/1970
Serial.println(tempo.weekday());              //* DIA DA SEMANA (DOMINGO = 1)
Serial.println(tempo.dayOfYear());            //* DIA DO ANO
Serial.println(tempo.isAM());                 //* VERDADEIRO CASO FOR ANTES DO MEIO DIA
Serial.println(tempo.isPM());                 //* VERDADEIRO CASO FOR DEPOIS DO MEIO DIA

  delay(1000);
}

void conectaWiFi()
{

  Serial.printf("CONECTANDO AO WIFI: %s", SSID);

  WiFi.begin(SSID, SENHA); //* INICIA O WIFI E SE CONECTA A REDE

  unsigned long tempoInicialWiFi = millis();

  while (WiFi.status() != WL_CONNECTED && millis() - tempoInicialWiFi < tempodeconexao) //* Verifica se o estado do wifi é diferente de conectado
  {
    Serial.print(".");
    delay(500);
  }

  if (WiFi.status() == WL_CONNECTED) //* verifica se o estado do wifi é igual conectado
  {
    Serial.println("\n WiFi conectado com sucesso!");
    Serial.print("ENDEREÇO IP:");
    Serial.println(WiFi.localIP());
  }
  else
  {
    Serial.println("\nERROA AO CONECTAR NO WIFI verifique a senha e a rede");
  }
}
void ReconectarWiFi()
{
  unsigned long tempoAtual = millis();
  static unsigned long tempoDaUltimaConexao = 0;

  if (tempoAtual - tempoDaUltimaConexao > tempodereconexao)
  {
    if (WiFi.status() != WL_CONNECTED)
    {
      Serial.println("\n Conexao Perdida! Tentando reconectar...");
      conectaWiFi();
    }
    tempoDaUltimaConexao = tempoAtual;
  }
}