#include "Led.h"

Led::Led(int pin)
{
    pino = pin;
    estadoLed = false;
    pinMode(pino, OUTPUT);
    digitalWrite(pino, LOW);
}

/**
 * @brief Desliga o led
 */
void Led::desligar()
{
    estadoLed = false;
    modoPiscar = false;
    digitalWrite(pino, estadoLed);
}
/**
 * @brief liga o led
 */
void Led::ligar()
{
    estadoLed = true;
    modoPiscar = false;
    digitalWrite(pino, estadoLed);
}
/**
 * @brief inverte o led
 */
void Led::inverter()
{
    estadoLed = !estadoLed;
    digitalWrite(pino, estadoLed);
}
/**
 * @param frequencia
 * @brief pisca o led
 */
void Led::piscar(float frequencia)
{
    if (frequencia == 0)
        return;
    intervalo = 1000.0 / (frequencia * 2);
    ultimaTroca = millis();
    modoPiscar = true;
}
/**
 * @brief Atualiza a piscada do led
 */
void Led::update()
{
    if (!modoPiscar)
        return;

    unsigned long agora = millis();
    if (agora - ultimaTroca >= intervalo)
    {
        inverter();
        ultimaTroca = agora;
    }
}
int Led::getPino()
{
    return pino;
}
int Led::getIntervalo()
{
    return intervalo;
}