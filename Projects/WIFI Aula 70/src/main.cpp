#include <Arduino.h>
#include <WiFi.h>
//? REDE PARA SE CONECTAR
const char *SSID = "MQTT";      //* Nome da rede
const char *SENHA = "info@134"; //*Senha da rede

//? CONSTANTE DE TEMPO
const unsigned long tempodeconexao = 15000;
const unsigned long tempodereconexao = 5000;

//? PROTOTIPAR FUNÇÕES
void conectaWiFi(void);
void ReconectarWiFi(void);

void setup()
{
  Serial.begin(9600);
  conectaWiFi();
}

void loop()
{
  ReconectarWiFi();
  
}

void conectaWiFi()
{

  Serial.printf("CONECTANDO AO WIFI: %s", SSID);

  WiFi.begin(SSID, SENHA); //* INICIA O WIFI E SE CONECTA A REDE

  unsigned long tempoInicialWiFi = millis();

  while (WiFi.status() != WL_CONNECTED && millis() - tempoInicialWiFi < tempodeconexao) //* Verifica se o estado do wifi é diferente de conectado
  {
    Serial.print("☼");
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
