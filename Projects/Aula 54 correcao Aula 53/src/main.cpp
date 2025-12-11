#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include <Bounce2.h>

//?INTANCIAS
LiquidCrystal_I2C lcd(0x27, 20, 4);
Bounce Botao1 = Bounce();
Bounce Botao2 = Bounce();
Bounce Botao3 = Bounce();

//? DEFINE DOS BOTOES
#define pinbotao1 23
#define pinbotao2 19
#define pinbotao3 15

//? VARIAVEIS GLOBAIS
int AnalogicaBranco = 0;
int AnalogicaVermelho = 0;
int AnalogicaVerde = 0;
int AnalogicaAmarelo = 0;
int Contagem = 0;
bool EstadoSelecao = 0;


void setup()
{
  Serial.print("");
  Botao1.attach(pinbotao1, INPUT_PULLUP);
  Botao2.attach(pinbotao2, INPUT_PULLUP);
  Botao3.attach(pinbotao3, INPUT_PULLUP);
}

void loop()
{
  Botao1.update();
  Botao2.update();
  Botao3.update();

 if (Botao3.fell())
  {
    EstadoSelecao = !EstadoSelecao;
  }


}                                                         