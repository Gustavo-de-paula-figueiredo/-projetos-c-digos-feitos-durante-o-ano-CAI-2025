#ifndef BOUNCEBR_H
#define BOUNCEBR_H

#include <Arduino.h>

class BouncerBR
{
private:
    uint8_t pino;
    bool estadoAtual = HIGH;
    bool estadoAnterior = HIGH;
    bool estadoConfirmado = HIGH;
    bool flagAlteracao = false;
    bool flagPressionado = false;
    bool flagSolto = false;

    unsigned long tempoInicioEstado = 0;
    unsigned long tempoFiltro = 50;
    unsigned long tempoUltimaMudanca = 0;
    unsigned long duracaoDeEstado = 0;

public:
    BouncerBR(uint8_t pin);

    void begin();
    void atualizacao();

    bool pressionado();
    bool solto();
    bool Alterou();
    unsigned long duracaoUltimoEstado();
    void configurarFiltro(unsigned long tempo);
};
#endif