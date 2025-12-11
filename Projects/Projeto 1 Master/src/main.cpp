#include <Arduino.h>
#include <BluetoothSerial.h>
#include <Bounce2.h>
#include <ArduinoJson.h> //? Forma de estruturar dados de forma organizada
#include <LiquidCrystal_I2C.h>

//*DEFINES==========================================
const char endSlave[] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00}; //? ENDREÇAMENTO
#define numBotoes 7
#define pinBotaoA 13
#define pinBotaoB 12
#define pinBotaoC 14
#define pinBotaoD 27
#define pinBotaoE 26
#define pinBotaoF 25
#define pinBotaoK 33
#define pinX 35
#define pinY 34

const char pinjoystick[] = {
    pinBotaoA,
    pinBotaoB,
    pinBotaoC,
    pinBotaoD,
    pinBotaoE,
    pinBotaoF,
    pinBotaoK};
// TODO fazer os analogicos X e Y

//*OBJETOS==========================================

BluetoothSerial BT; //?DECLARA O OBJETO BLUETOOTH

Bounce *joystick = new Bounce[numBotoes];

JsonDocument doc;

LiquidCrystal_I2C lcd(0x27, 20, 4);

//*VARIAVEIS=========================================
bool Piscaled = 0;
int velocidadePisca = 0;
bool estadoLed = 0;

unsigned long tempoAnterior = 0;

//*Prototipar========================================
void iniciarBT();
void reconctarBT();
//*====================================================================
void setup() //! SETUP ESTÁ AQUI!!!
{
  Serial.begin(9600);
  lcd.init(9600);
  lcd.backlight();
  iniciarBT();

  enum pinsBotoes
  {
    BotaoA = 0,
    BotaoB = 1,
    BotaoC = 2,
    BotaoD = 3,
    BotaoE = 4,
    BotaoF = 5,
    BotaoK = 6,
  };

  for (char i = 0; i < numBotoes; i++)
  {
    joystick[i].attach(pinjoystick[i], INPUT);
  }
}
void loop() //! LOOP ESTÁ AQUI!!!
{
  bool atualicacao = false;
  bool mudamcaBotoes[numBotoes] = {0, 0, 0, 0, 0, 0, 0};
  bool estadoBotoes[numBotoes] = {0, 0, 0, 0, 0, 0, 0};

  static int analogicaAnterior[2] = {9, 9};
  int analogicoAtual[2] = {analogRead(pinX) / 200, analogRead(pinY) / 200};

  doc.clear(); //? LIMPA O DOC
  for (char j = 0; j < numBotoes; j++)
  {
    joystick[j].update();

    if (joystick[j].changed()) //? VERIFICA SE OUVE MUDANÇA EM ALGUM BOTAO
    {
      char chave[10];
      sprintf(chave, "botao%d", j)
          doc[chave] = joystick[j].read();
      estadoBotoes[j] + 1;
      estadoBotoes[j] = joystick[j].read();
      atualicacao = true;
    }
  }
  if (analogicoAtual[0] != analogicaAnterior[0])
  {
    doc["anX"] = analogicoAtual[0];
    atualicacao = true;
  }
  if (analogicoAtual[1] != analogicaAnterior[1])
  {
    doc["anY"] = analogicoAtual[1];
    atualicacao = true;
  }

  analogicaAnterior[0] = analogicoAtual[0];
  analogicaAnterior[1] = analogicoAtual[1];

  String payload;

  if (atualicacao)
  {
    serializeJson(doc, payload);
    Serial.println(payload);
  }

  if (BT.connect())
  {
    BT.println(payload);
  }
  else
  {
    reconctarBT();
  }

  if (atualicacao)
  {
    for (int i = 0; i < numBotoes; i++)
    {
      if (mudamcaBotoes[i])
      {
        lcd.setCursor(0, 0);
        lcd.printf("Botao %d esta %s", i, estadoBotoes ? "pressionado" : "solto");
      }
    }
  }
}

void reconctarBT()
{
  if (BT.connect())
  {
    return;
  }
  Serial.println("tentando reconectar...");
  BT.end();
  delay(1000);
  iniciarBT();
}

void iniciarBT()
{
  if (BT.begin("EspGustavoP", true)) //*Inicia o Blue
  {
    Serial.println("Funcionou");
  }
  else
  {
    Serial.println("Flopou");
    Serial.println("Serei reiniciado em:");
    for (char i = 3; i > 0; i--)
    {
      Serial.printf("%d..........\n\f", i);
      delay(1000);
    }
    ESP.restart(); //? SERVE PARA RESETAR O ESP32(NESSE CASO EM CASO DE ERRO)
  }
  if (BT.connect(endSlave))
  {
    Serial.println("Conectado com o SLAVE");
  }
  else
  {
    Serial.println("Não conectado o SLAVE");
  }
}