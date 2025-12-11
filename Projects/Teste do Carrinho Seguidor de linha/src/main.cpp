#include <Arduino.h>
#include <Adafruit_MCP23X17.h>

Adafruit_MCP23X17 mcp;

bool leituraBit(uint8_t valor, uint8_t bit);

void setup()
{
  Serial.begin(9600);
  mcp.begin_I2C();

  for (int p = 0; p <= 7; p++)
  {
    mcp.pinMode(p, INPUT); //! Do 0 ao 7 todos os sensores do seguidor de linha
  }
  mcp.pinMode(8, OUTPUT); //! IR(Todos os 8 Leds infra vermelho)
  mcp.digitalWrite(8, HIGH);
}

void loop()
{
  uint8_t Leitura = mcp.readGPIOA();
  for (int b = 0; b <= 7; b++)
    Serial.print(leituraBit(Leitura, b));
  Serial.print("\t");
  Serial.println(Leitura, HEX);
}

bool leituraBit(uint8_t valor, uint8_t bit)
{
  return ((valor >> bit) & 0x01);
}
