#include <Arduino.h>
#include <Adafruit_PN532.h>

Adafruit_PN532 nfc(-1, -1);
uint8_t ultimoUID[7];
uint8_t ultimoTamUID = 0;
bool estadoCartao = 0;
bool primeiroUso = true;

unsigned long ultimaLeitura = 0;
const unsigned long tempoDebounce = 400; // evitar repetição sem travar

bool mesmoUID(uint8_t *a, uint8_t tamA, uint8_t *b, uint8_t tamB)
{
  if (tamA != tamB)
    return false;
  for (int i = 0; i < tamA; i++)
    if (a[i] != b[i])
      return false;
  return true;
}

void loop()
{
  uint8_t uid[7];
  uint8_t uidLength;

  bool sucesso = nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLength);

  if (sucesso)
  {
    unsigned long agora = millis();

    // evita leituras duplicadas mas sem travar o código
    if (agora - ultimaLeitura < tempoDebounce)
      return;

    ultimaLeitura = agora;

    if (primeiroUso)
    {
      memcpy(ultimoUID, uid, uidLength);
      ultimoTamUID = uidLength;

      estadoCartao = 1;
      primeiroUso = false;

      Serial.println(1);
    }
    else
    {
      if (mesmoUID(uid, uidLength, ultimoUID, ultimoTamUID))
      {
        estadoCartao = !estadoCartao;
        Serial.println(estadoCartao);
      }
      else
      {
        // novo cartão → começa em 1
        memcpy(ultimoUID, uid, uidLength);
        ultimoTamUID = uidLength;

        estadoCartao = 1;
        Serial.println(1);
      }
    }
  }
}