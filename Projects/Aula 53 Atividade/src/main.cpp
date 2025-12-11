#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include <Bounce2.h>

//! FEITO ATE O NUMERO 9
//! GUSTAVO DE PAULA  E ANNA BEATRIZ

//?INTANCIAS
LiquidCrystal_I2C lcd(0x27, 20, 4);
Bounce Botao1 = Bounce();
Bounce Botao2 = Bounce();
Bounce Botao3 = Bounce();

//? DEFINE DOS LEDS
#define ledBranco 2
#define ledVermelho 4
#define ledVerde 32
#define ledAmarelo 35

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

//? CHAMAR FUNÇÃO
void SetaDeSelecao(int posicao);

void setup()
{
  Serial.begin(9600);
  Botao1.attach(pinbotao1, INPUT_PULLUP);
  Botao2.attach(pinbotao2, INPUT_PULLUP);
  Botao3.attach(pinbotao3, INPUT_PULLUP);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print(">");

  lcd.setCursor(3, 0);
  lcd.print("Led Blanco");
  lcd.setCursor(3, 1);
  lcd.print("led Rojo");
  lcd.setCursor(3, 2);
  lcd.print("led Amarillo");
  lcd.setCursor(3, 3);
  lcd.print("led Verde");
}
void loop()
{
  Botao1.update();
  Botao2.update();
  Botao3.update();
  //!-------------------------------------
  Serial.println(AnalogicaBranco);
  if (Botao1.fell() && EstadoSelecao == 0)
  {
    Contagem++;

    if (Contagem > 3)
    {
      Contagem = 0;
    }
  }
  if (Botao2.fell() && EstadoSelecao == 0)
  {
    Contagem--;

    if (Contagem < 0)
    {
      Contagem = 3;
    }
  }
  if (Botao3.fell())
  {
    EstadoSelecao = !EstadoSelecao;
  }

  //! ---------------------------------------------------

  //* MANIPULAR INTENSIDADES
  //? Aumentar variavel intensidade

  if (Botao2.fell())
  {
    if (Contagem == 2 && EstadoSelecao == 1)
    {
      if (AnalogicaAmarelo < 100)
      {
        AnalogicaAmarelo = AnalogicaAmarelo + 10;
      }
    }

    if (Contagem == 3 && EstadoSelecao == 1)
    {
      if (AnalogicaVerde < 100)
      {
        AnalogicaVerde = AnalogicaVerde + 10;
      }
    }

    if (Contagem == 1 && EstadoSelecao == 1)
    {
      if (AnalogicaVermelho < 100)
      {
        AnalogicaVermelho = AnalogicaVermelho + 10;
      }
    }

    if (Contagem == 0 && EstadoSelecao == 1)
    {
      if (AnalogicaVermelho < 100)
      {
        AnalogicaBranco = AnalogicaBranco + 10;
      }
    }
  }

  //? Diminuir variavel intensidade

  if (Botao2.fell())
  {
    if (Contagem == 2 && EstadoSelecao == 1)
    {
      if (AnalogicaAmarelo > 0)
      {
        AnalogicaAmarelo = AnalogicaAmarelo - 10;
      }
    }

    if (Contagem == 3 && EstadoSelecao == 1)
    {
      if (AnalogicaVerde > 0)
      {
        AnalogicaVerde = AnalogicaVerde - 10;
      }
    }

    if (Contagem == 1 && EstadoSelecao == 1)
    {
      if (AnalogicaVermelho > 0)
      {
        AnalogicaVermelho = AnalogicaVermelho - 10;
      }
    }

    if (Contagem == 0 && EstadoSelecao == 1)
    {
      if (AnalogicaVermelho > 0)
      {
        AnalogicaBranco = AnalogicaBranco - 10;
      }
    }
  }
  //!-------------------------------------------------------

  //* LCDS INTENSIDADE

  lcd.setCursor(16, 0);
  lcd.print(AnalogicaBranco);
  lcd.print("%");

  lcd.setCursor(16, 1);
  lcd.print(AnalogicaVermelho);
  lcd.print("%");

  lcd.setCursor(16, 2);
  lcd.print(AnalogicaVerde);
  lcd.print("%");

  lcd.setCursor(16, 3);
  lcd.print(AnalogicaAmarelo);
  lcd.print("%");

  SetaDeSelecao(Contagem);

  //!---------------------------------------------------------

  //* LEDS

  analogWrite(ledBranco, AnalogicaBranco * 2.55);
  analogWrite(ledVermelho, AnalogicaVermelho * 2.55);
  analogWrite(ledVerde, AnalogicaVerde * 2.55);
  analogWrite(ledAmarelo, AnalogicaAmarelo * 2.55);

  //!---------------------------------------------------------

  SetaDeSelecao(Contagem); // Função para a seta de seleção funcionar bonitinhamente
}

void SetaDeSelecao(int posicao)
{
  if (posicao == 0)
  {
    lcd.setCursor(0, 0);
    lcd.print(">");
    lcd.setCursor(0, 1);
    lcd.print(" ");
    lcd.setCursor(0, 2);
    lcd.print(" ");
    lcd.setCursor(0, 3);
    lcd.print(" ");
  }
  if (posicao == 1)
  {
    lcd.setCursor(0, 0);
    lcd.print(" ");
    lcd.setCursor(0, 1);
    lcd.print(">");
    lcd.setCursor(0, 2);
    lcd.print(" ");
    lcd.setCursor(0, 3);
    lcd.print(" ");
  }
  if (posicao == 2)
  {
    lcd.setCursor(0, 0);
    lcd.print(" ");
    lcd.setCursor(0, 1);
    lcd.print(" ");
    lcd.setCursor(0, 2);
    lcd.print(">");
    lcd.setCursor(0, 3);
    lcd.print(" ");
  }
  if (posicao == 3)
  {
    lcd.setCursor(0, 0);
    lcd.print(" ");
    lcd.setCursor(0, 1);
    lcd.print(" ");
    lcd.setCursor(0, 2);
    lcd.print(" ");
    lcd.setCursor(0, 3);
    lcd.print(">");
  }
}
