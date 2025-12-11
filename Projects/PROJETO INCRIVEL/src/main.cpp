#include <Arduino.h> 
#include <BluetoothSerial.h>
#include <Bounce2.h>
#include <ArduinoJson.h>

#define ledSla 4
#define botao1 21
int Intensidade = 0;

Bounce botaosla = Bounce(); 

void setup()
{
  Serial.begin(9600);
  botaosla.attach(botao1, INPUT_PULLUP);
  pinMode(ledSla, OUTPUT);

  
}
void loop()
{
  botaosla.update();

  if (botaosla.fell()) //* vai dizer quando o botao foi presionado 
  {
    if(Intensidade < 100)//* impede que aumente o valor alem de 100
    {
      Intensidade += 10;//*Adiciona 10 na variavel "intensidade" 
       
    }
  }

 Serial.println(Intensidade);
  analogWrite(ledSla, Intensidade * 2.55);//? Ou seja, toda vez que  o botao for pressionado ele vai adiconar 10 na variavel da intensidade (que se encontra no analogWrite tambem)
  //* o "* 2.55" é necessario pois a leitura analogica é de 0 a 255, assim se a intensidade estiver em 10 na verdade ela está em 25.5(10 * 2.55 = 25.5)
}
