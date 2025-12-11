#include <Arduino.h>
#include <Adafruit_MCP23X17.h>

//-----Objeto-----

Adafruit_MCP23X17 mcp;

void setup()
{
  mcp.begin_I2C();
  mcp.pinMode(10, OUTPUT);
  mcp.pinMode(11, OUTPUT);
  mcp.pinMode(12, OUTPUT);
  mcp.pinMode(13, OUTPUT);
  mcp.pinMode(14, OUTPUT);
  mcp.pinMode(15, OUTPUT);
}

void loop()
{
  mcp.digitalWrite(10, HIGH); //! SETA DIREITA (VISAO DO MOTORISTA)
  delay(1000);
  mcp.digitalWrite(10, LOW);
  delay(1000);

    mcp.digitalWrite(11, HIGH);  //! FAROL DIREITO DA FRENTE 
  delay(1000);
  mcp.digitalWrite(11, LOW);
  delay(1000);

    mcp.digitalWrite(12, HIGH); //! FAROL ESQUERDA DA FRENTE
  delay(1000);
  mcp.digitalWrite(12, LOW);
  delay(1000);

    mcp.digitalWrite(13, HIGH); //! SETA ESQUERDA (VISAO DO MOTORISTA)
  delay(1000);
  mcp.digitalWrite(13, LOW);
  delay(1000);

    mcp.digitalWrite(14, HIGH); //! LANTERNA ESQUERDA
  delay(1000);
  mcp.digitalWrite(14, LOW);
  delay(1000);
 
    mcp.digitalWrite(15, HIGH); //! LANTERNA DIREITA
  delay(1000);
  mcp.digitalWrite(15, LOW);
  delay(1000);
}
