#include <Arduino.h>
#include <Adafruit_MCP23X17.h>
#include <Adafruit_ADS1X15.h>
#include <ArduinoJson.h>
#include <PubSubClient.h>
#include <VL53L0X.h>
#include <Wire.h>
#include "Funcoes.h"


Adafruit_ADS1115 ads;
VL53L0X SensorProximidade;



void setup()
{
  inicializarMCP();
  inicializarPWM();
  ads.begin();
}

void loop()
{
frente();
}