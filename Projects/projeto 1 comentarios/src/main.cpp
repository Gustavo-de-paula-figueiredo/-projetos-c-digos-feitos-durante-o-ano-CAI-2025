#include <Arduino.h>
#include <BluetoothSerial.h>
#include <Bounce2.h>           // Biblioteca para debouncing de botões
#include <ArduinoJson.h>       // Biblioteca para estruturar dados em JSON
#include <LiquidCrystal_I2C.h> // Biblioteca para controle de display LCD I2C

//*DEFINES==========================================
// Definição de endereços e pinos
const char endSlave[] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00}; // Endereço do dispositivo slave Bluetooth
#define numBotoes 7                                           // Número total de botões
// Definição dos pinos para os botões
#define pinBotaoA 13
#define pinBotaoB 12
#define pinBotaoC 14
#define pinBotaoD 27
#define pinBotaoE 26
#define pinBotaoF 25
#define pinBotaoK 33
#define pinX 35 // Pino do eixo X do joystick analógico
#define pinY 34 // Pino do eixo Y do joystick analógico

// Array contendo os pinos dos botões
const char pinjoystick[] = {
    pinBotaoA, pinBotaoB, pinBotaoC, pinBotaoD, pinBotaoE, pinBotaoF, pinBotaoK};

//*OBJETOS==========================================

BluetoothSerial BT; // Objeto para comunicação Bluetooth

Bounce *joystick = new Bounce[numBotoes]; // Array de objetos Bounce para debouncing dos botões

JsonDocument doc; // Objeto JSON para estruturar os dados

LiquidCrystal_I2C lcd(0x27, 20, 4); // Objeto para controle do LCD I2C

//*VARIAVEIS=========================================
bool Piscaled = 0;       // Flag para controle de LED piscante
int velocidadePisca = 0; // Velocidade de piscar o LED
bool estadoLed = 0;      // Estado atual do LED

unsigned long tempoAnterior = 0; // Controle de tempo para funções

//*Prototipar========================================
void iniciarBT();   // Função para iniciar o Bluetooth
void reconctarBT(); // Função para reconectar o Bluetooth

//*====================================================================
void setup() //! SETUP ESTÁ AQUI!!!
{
  Serial.begin(9600); // Inicia comunicação serial
  lcd.init();         // Inicia LCD com taxa de 9600 bps
  lcd.backlight();    // Liga o retroiluminamento do LCD
  iniciarBT();        // Inicia o Bluetooth

  // Enumeração dos botões para facilitar o controle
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

  // Configuração dos pinos de entrada dos botões
  for (char i = 0; i < numBotoes; i++)
  {
    joystick[i].attach(pinjoystick[i], INPUT); // Atribui pinos aos objetos Bounce
  }
}

void loop() //! LOOP ESTÁ AQUI!!!
{
  bool atualicacao = false;                              // Flag que indica se houve atualização
  bool mudamcaBotoes[numBotoes] = {0, 0, 0, 0, 0, 0, 0}; // Armazena mudanças nos botões
  bool estadoBotoes[numBotoes] = {0, 0, 0, 0, 0, 0, 0};  // Estado atual de cada botão

  // Controle dos valores analógicos (joystick)
  static int analogicaAnterior[2] = {9, 9};                                 // Valores anteriores de X e Y
  int analogicoAtual[2] = {analogRead(pinX) / 200, analogRead(pinY) / 200}; // Leitura dos valores atuais de X e Y

  doc.clear(); // Limpa o objeto JSON

  // Verifica o estado dos botões
  for (char j = 0; j < numBotoes; j++)
  {
    joystick[j].update(); // Atualiza o estado do botão

    if (joystick[j].changed()) // Se houve mudança no botão
    {
      char chave[10];
      sprintf(chave, "botao%d", j);         // Cria a chave para o botão
      doc[chave] = joystick[j].read();      // Atualiza o estado do botão no JSON
      estadoBotoes[j] + 1;                  // Incrementa o estado do botão
      estadoBotoes[j] = joystick[j].read(); // Atribui o novo estado ao botão
      atualicacao = true;                   // Marca que houve atualização
    }
  }

  // Verifica se houve alteração nos valores analógicos
  if (analogicoAtual[0] != analogicaAnterior[0])
  {
    doc["anX"] = analogicoAtual[0]; // Atualiza valor de X no JSON
    atualicacao = true;             // Marca que houve atualização
  }
  if (analogicoAtual[1] != analogicaAnterior[1])
  {
    doc["anY"] = analogicoAtual[1]; // Atualiza valor de Y no JSON
    atualicacao = true;             // Marca que houve atualização
  }

  // Atualiza os valores anteriores de X e Y
  analogicaAnterior[0] = analogicoAtual[0];
  analogicaAnterior[1] = analogicoAtual[1];

  String payload; // String que armazenará os dados JSON convertidos

  if (atualicacao) // Se houve alguma atualização
  {
    serializeJson(doc, payload); // Serializa os dados em JSON para a string payload
    Serial.println(payload);     // Exibe o payload no monitor serial
  }

  // Verifica se o Bluetooth está conectado e envia os dados
  if (BT.connect())
  {
    BT.println(payload); // Envia o payload via Bluetooth
  }
  else
  {
    reconctarBT(); // Tenta reconectar se não estiver conectado
  }

  // Se houver atualização, exibe o estado dos botões no LCD
  if (atualicacao)
  {
    for (int i = 0; i < numBotoes; i++)
    {
      if (mudamcaBotoes[i]) // Se houve mudança no botão
      {
        lcd.setCursor(0, 0);                                                       // Define o cursor do LCD
        lcd.printf("Botao %d esta %s", i, estadoBotoes ? "pressionado" : "solto"); // Exibe o estado do botão
      }
    }
  }
}

// Função para tentar reconectar o Bluetooth
void reconctarBT()
{
  if (BT.connect()) // Tenta reconectar
  {
    return; // Se conectado, sai da função
  }
  Serial.println("tentando reconectar..."); // Exibe mensagem no serial
  BT.end();                                 // Encerra a conexão Bluetooth
  delay(1000);                              // Aguarda 1 segundo
  iniciarBT();                              // Tenta iniciar o Bluetooth novamente
}

// Função para inicializar o Bluetooth
void iniciarBT()
{
  if (BT.begin("EspGustavoP", true)) //*Inicia o Bluetooth com o nome "EspGustavoP"
  {
    Serial.println("Funcionou"); // Exibe mensagem de sucesso no serial
  }
  else
  {
    Serial.println("Flopou"); // Exibe mensagem de erro no serial
    Serial.println("Serei reiniciado em:");
    for (char i = 3; i > 0; i--)
    {
      Serial.printf("%d..........\n\f", i); // Exibe contagem regressiva no serial
      delay(1000);                          // Aguarda 1 segundo
    }
    ESP.restart(); // Reinicia o ESP32
  }
  if (BT.connect(endSlave)) // Tenta conectar com o dispositivo slave
  {
    Serial.println("Conectado com o SLAVE"); // Exibe sucesso no serial
  }
  else
  {
    Serial.println("Não conectado o SLAVE"); // Exibe falha na conexão
  }
}
