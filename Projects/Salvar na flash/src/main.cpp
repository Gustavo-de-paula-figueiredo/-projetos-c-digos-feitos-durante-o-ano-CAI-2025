#include <Arduino.h>
#include <Bounce2.h>
#include <Preferences.h>

//------DEFINICOES--------//
#define pinBotao 0

//----DEFINICAO DE OBJETO-----//
Bounce Botao = Bounce();
Preferences Prefs;

//----VARIAVEIS GLOBAIS----//
int contagem = 0;
String nomeUsuario;

void setup()
{
  Serial.begin(9600);
  Serial.println("Novo usuario S/N");

  while (!Serial.available())
  {
  }

  char resposta = Serial.read();

  if (resposta == 's' || resposta == 'S')
  {
    Serial.print("Digite seu nome:");
    while (!Serial.available())
    {
    }
    nomeUsuario = Serial.readStringUntil('\n');
    nomeUsuario.trim();
    Prefs.begin("WorkSpace", false);
    Prefs.getString("Usuario", nomeUsuario);
    Prefs.end();
  }
  else
  {
       Prefs.begin("WorkSpace", true);
       nomeUsuario = Prefs.getString("Usuario", "Anonimo");
       Prefs.end();
  }

  Serial.printf("Usuario %s Conectado \n", nomeUsuario);

  Prefs.begin("WorkSpace", false);
  contagem = Prefs.getInt("contagemSalva", 0); // le o valor da chave no Wokrspace
  Prefs.end();

  Botao.attach(pinBotao, INPUT_PULLUP);
  Serial.printf("Valor iniciado em %d \n", contagem);
}

void loop()
{
  Botao.update();

  if (Botao.fell() == true)
  {

    Prefs.begin("WorkSpace", false); // abrir o workspace como leitura e gravacao
    Prefs.putInt("contagemSalva", ++contagem);
    Prefs.end();
    Serial.printf("Foi pressionado %d vezes \n", contagem);
  }
}
