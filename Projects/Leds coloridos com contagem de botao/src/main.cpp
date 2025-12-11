#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include <Bounce2.h>

#define pinbotao1 0
Adafruit_NeoPixel ledRGB(1, 48, NEO_GRB);
Bounce Botao1 = Bounce();
int r = 0;
int g = 0;
int b = 0;
int contagem = 0;

void setup()
{
  Serial.begin(9600);
  ledRGB.setPixelColor(0, ledRGB.Color(0, 0, 0));
  ledRGB.begin();
  ledRGB.setBrightness(200);
  Botao1.attach(pinbotao1, INPUT_PULLUP);
}

void loop()
{
  Botao1.update();

  if (Botao1.fell())
  {
    contagem++;
    Serial.println(contagem);
  }
  if (contagem >= 10)
  {
    contagem = -1;
  }

  switch (contagem)
  {
  case 0:
    ledRGB.setPixelColor(0, ledRGB.Color(242, 130, 250));
    ledRGB.show();
    break;
  case 1:
    ledRGB.setPixelColor(0, ledRGB.Color(0, 100, 0));
    ledRGB.show();
    break;
  case 2:
    ledRGB.setPixelColor(0, ledRGB.Color(0, 0, 100));
    ledRGB.show();
    break;
  case 3:
    ledRGB.setPixelColor(0, ledRGB.Color(100, 100, 0));
    ledRGB.show();
    break;
  case 4:
    ledRGB.setPixelColor(0, ledRGB.Color(100, 0, 100));
    ledRGB.show();
    break;
  case 5:
    ledRGB.setPixelColor(0, ledRGB.Color(0, 100, 100));
    ledRGB.show();
    break;
  case 6:
    ledRGB.setPixelColor(0, ledRGB.Color(100, 100, 100));
    ledRGB.show();
    break;
  case 7:
    ledRGB.setPixelColor(0, ledRGB.Color(50, 100, 50));
    ledRGB.show();
    break;
  case 8:
    ledRGB.setPixelColor(0, ledRGB.Color(100, 69, 24));
    ledRGB.show();
    break;
  case 9:
    ledRGB.setPixelColor(0, ledRGB.Color(77, 8, 10));
    ledRGB.show();
    break;
  case 10:
    ledRGB.setPixelColor(0, ledRGB.Color(5, 0, 9));
    ledRGB.show();
    break;

  default:
    break;
  }
}