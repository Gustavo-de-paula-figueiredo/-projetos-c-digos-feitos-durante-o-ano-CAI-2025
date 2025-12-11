#include <Arduino.h>
#include <TFT_eSPI.h>
#include "Imagem.h"

TFT_eSPI tft;

void setup()
{
tft.init();// liga o Display
tft.setRotation(0); //* Rotaciona o conteudo do display
tft.fillScreen(100421);
/*Cores padroes
Black
Blue
Red
Green
Cyan
Magenta
Yellow
White
Orange
Pink
Purple
Grey
*/
//tft.setTextColor(TFT_YELLOW);
//tft.setTextFont(2);
//tft.drawString("", 10, 10);

//tft.setCursor(10, 40);
//tft.print("");

//tft.drawRect(10, 50, 100, 10, TFT_MAGENTA);
//tft.fillRect(10, 50, 100, 10, TFT_MAGENTA);
//tft.drawRoundRect(10,70,200,50,10,TFT_CYAN);//(x1,y1,x2,y2,raio, cor)
//tft.fillRoundRect(10,70,200,50,10,TFT_CYAN);//(x1,y1,x2,y2,raio, cor)

//---------------CIRCULOS-----------------
//tft.drawCircle(120,120,30, TFT_GREENYELLOW);
//tft.fillCircle(120,120,30, TFT_GREENYELLOW);

//---------------TRIANGULOS---------------
//tft.drawTriangle()

//tft.pushImage(0,0,240,240, Gubby);
//delay(5000);
//tft.pushImage(0,0,240,240, Mitski);

for (int x = 0; x <= 240; x += 20) {
  tft.drawLine(x, 0, x, 240, TFT_DARKGREY);
  tft.setCursor(x + 2, 0);
  tft.print(x);
}

for (int y = 0; y <= 240; y += 20) {
  tft.drawLine(0, y, 240, y, TFT_DARKGREY);
  tft.setCursor(0, y + 2);
  tft.print(y);
}

}

void loop()
{

}
