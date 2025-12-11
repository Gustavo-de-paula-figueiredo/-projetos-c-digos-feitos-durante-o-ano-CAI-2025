#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

#define pinLed 5
#define Button 4

LiquidCrystal_I2C lcd(0x27, 20, 4);

byte Sprite1[] = {
    B11100,
    B10100,
    B10100,
    B10110,
    B01101,
    B00101,
    B00101,
    B00111};

byte Sprite2[] = {
    B11100,
    B10110,
    B10101,
    B10101,
    B10101,
    B10101,
    B01101,
    B00111};

byte Sprite3[] = {
  
    B11111,
    B10101,
    B10101,
    B10101,
    B10101,
    B10101,
    B10101,
    B11111};

byte Sprite4[] = {
    B11100,
    B10100,
    B01100,
    B00000,
    B00000,
    B00110,
    B00101,
    B00111};

void setup()
{
  pinMode(Button, INPUT_PULLUP);
  pinMode(pinLed, OUTPUT);
  lcd.init();
  lcd.createChar(0, Sprite1);
  lcd.createChar(1, Sprite2);
  lcd.createChar(2, Sprite3);
  lcd.createChar(3, Sprite4);
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.write(3);
  lcd.setCursor(2, 0);
  lcd.print("TRANCADO");
}
void loop()
{
  bool ButtonStates = digitalRead(Button);
  static bool afterStates = 0;
  static bool LedStates = 0;
  static unsigned long timeChanged = 0;
  unsigned long timeNow = millis();
  static bool finalAction = 1;

  //! INICIA O TRATAMENTO DE R.UIDO DO BOTÃO

  if (ButtonStates != afterStates) //* Detecta mudança no Botão
  {
    timeChanged = timeNow; //* Atualiza o tempo da ultima mudança
  }

  if (timeNow - timeChanged > 50) //*Verifica se o tempo se manteve estavel tempo suficienta
  {
    if (ButtonStates != finalAction) //*Verifica se a informação é a primeira vez sendo executada
    {
      finalAction = ButtonStates; //* Atualiza o estado já processecado para evitar repetições
      if (ButtonStates == 0)
      {
        if (LedStates == 1)
          lcd.setCursor(0, 0);
        delay(100);
        lcd.setCursor(0, 0);
        delay(100);
        lcd.write(0);
        lcd.setCursor(0, 0);
        lcd.write(1);
        delay(100);
        lcd.setCursor(0, 0);
        lcd.write(2);
        delay(100);
        lcd.setCursor(2, 0);
        lcd.print("DESTRANCADO");
        LedStates = !LedStates;
        digitalWrite(pinLed, LedStates);

        if (LedStates == 0)
        {
          lcd.setCursor(0, 0);
          lcd.write(2);
          delay(100);
          lcd.setCursor(0, 0);
          lcd.write(1);
          delay(100);
          lcd.setCursor(0, 0);
          lcd.write(0);
          delay(100);
          lcd.setCursor(0, 0);
          lcd.write(3);
          delay(500);
          lcd.setCursor(2, 0);
          lcd.print("TRANCADO    ");
        }
      }
      else
      {
      }
    }
  }
  afterStates = ButtonStates;
}