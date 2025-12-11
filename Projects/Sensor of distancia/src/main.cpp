#include <Arduino.h>
#include <VL53L0X.h>

VL53L0X sensorProximidade;
void setup()
{
  Serial.begin(9600);
  Wire.begin(8, 9); //? Comunicação I2C (SDA, SCL)
  //*ENDEREÇO PADRÃO 0x29
  if (!sensorProximidade.init(0x2A))//? Caso sensor não Inicie
  {
    Serial.print("Falha no sensor :(");
     while (1);
  }

  // sensorProximidade.setAddress(0x2A);
  // sensorProximidade.setMeasurementTimingBudget(20000); //? TEMPO MAXIMO DA LEITURA EM MICRO SEGUNDOS
  // sensorProximidade.startContinuous(25);               //? ATIVA A LEITURA AUTOMATICA A CADA 25 MILLIS SEGUNDOS
  // sensorProximidade.setTimeout(100);
}
void loop()
{

//   uint16_t distancia = sensorProximidade.readRangeContinuousMillimeters() / 10;

// if(sensorProximidade.timeoutOccurred())
// {
//   Serial.println("Timeout na leitura do sensor");
// }
// else
// {
//   Serial.printf("distancia atual do objeto: %d cm\n", distancia);
// }


//   delay(1000);
}
