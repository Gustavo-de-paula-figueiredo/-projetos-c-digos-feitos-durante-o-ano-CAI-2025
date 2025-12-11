#include "BotaoBR.h"

/**
 * @brief construtor da classe BouncerBR
 *
 * @param pin numero do pino digital do botao
 */
BouncerBR::BouncerBR(uint8_t pin) : pino(pin)
{
}

/**
 * @brief inicializa o botao
 *
 * configura o pino como entrada. o modo pull UP
 */
void BouncerBR::begin()
{
    pinMode(pino, INPUT_PULLUP);
    estadoAtual = digitalRead(pino);
    estadoAnterior = estadoAtual;
    estadoConfirmado = estadoAtual;
    tempoInicioEstado = millis();
}

/**
 * @brief define o tempo do filtro para se adptar a todo tipo de botao :)
 *
 * @param tempo novo tempo de filtro em millisegundos <3
 */
void BouncerBR::configurarFiltro(unsigned long tempo)
{
    tempoFiltro = tempo;
}
/**
 * @brief Atualiza o estado interno do botao
 *
 * Deve ser usada apenas frequentemente dentro do loop
 *
 */
void BouncerBR::atualizacao()
{
    unsigned long agora = millis();
    estadoAtual = digitalRead(pino);
    flagAlteracao = false;
    flagPressionado = false;
    flagSolto = false;

    if (estadoAtual != estadoAnterior)
        tempoUltimaMudanca = agora;

    if ((agora - tempoUltimaMudanca) >= tempoFiltro)
    {
        if (estadoAtual != estadoConfirmado)
        {
            estadoConfirmado = estadoAtual;
            duracaoDeEstado = agora - tempoInicioEstado;
            tempoInicioEstado = agora;
            flagAlteracao = true;

            if (!estadoAtual) //? Botao presionado
            {
                flagPressionado = true;
            }
            else //?Botao solto
            {
                flagSolto = true;
            }
        }
    }
    estadoAnterior = estadoAtual;
}
/**
 * @brief verifica se o botao acabou de ser pressionado
 *
 * @return true se houver uma transição para pressionado
 */
bool BouncerBR::pressionado()
{
    return flagPressionado;
}
/**
 * @brief verifica se o botao acabou de ser solto
 *
 * @return true se houver uma transição para solto
 */
bool BouncerBR::solto()
{
    return flagSolto;
}
/**
 * @brief verifica se houver mudança no estado do botão
 *
 * @return true se o estado mudar
 */
bool BouncerBR::Alterou()
{
    return flagAlteracao;
}
/**
 * @brief retorna a duracao do  estado mantido
 *
 * @return tempo em millisegundos que o botão permaneceu no ultimo estado
 */
unsigned long BouncerBR::duracaoUltimoEstado()
{
    return duracaoDeEstado;
}