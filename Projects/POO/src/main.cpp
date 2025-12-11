#include <Arduino.h>
#include "Led.h"

Led ledAmarelo(5);
Led ledVermelho(4);
Led ledverde(18);

void setup()
{
ledAmarelo.piscar(7);
ledverde.piscar(6);
ledVermelho.piscar(5);
}

void loop()
{
ledAmarelo.update();
ledverde.update();
ledVermelho.update();

}
