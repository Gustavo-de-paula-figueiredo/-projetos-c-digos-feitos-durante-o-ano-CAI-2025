#include <Arduino.h>
//--------------Encoders
#define encoder0A 48
#define encoder0B 47

//------------- Motores
#define m0Dir 18
#define m0Esq 3

const int8_t tabelaDeTransicao[4][4] =
    {
        //      0  1  2  3 <- estadoAnterior
        /*0*/ {0, 1, -1, 0},
        /*1*/ {-1, 0, 0, 1},
        /*2*/ {1, 0, 0, -1},
        /*3*/ {0, -1, 1, 0}

};

void setup()
{
  Serial.begin(9600);
  pinMode(48, INPUT);
  pinMode(47, INPUT);
}

void loop()
{
  static bool estadoAnteriorB = 0;
  static bool estadoAnteriorA = 0;
  bool estadoAtualA = gpio_get_level((gpio_num_t)48);
  bool estadoAtualB = gpio_get_level((gpio_num_t)47);

  int estadoAtualEncoder = (estadoAtualA << 1) | estadoAtualB;

  static int estadoAnteriorEncoder = 3;
  static int contador = 0;
  static int acumuladorDeMovimento = 0;

  if (estadoAtualEncoder != estadoAnteriorEncoder)
  {
    Serial.println( tabelaDeTransicao[estadoAtualEncoder][estadoAnteriorEncoder]);

    acumuladorDeMovimento += tabelaDeTransicao[estadoAtualEncoder][estadoAnteriorEncoder];
    estadoAnteriorEncoder = estadoAtualEncoder;
  }

}

// void setup()
// {
//   Serial.begin(9600);
//  pinMode(48,INPUT);//sensor

// }

// void loop()
// {
// static bool estadoAnterior = 0;
//   bool estadoAtual = digitalRead(48);
//   static int contagem = 0;

//   if (estadoAtual != estadoAnterior)
//   {
//     estadoAnterior = estadoAtual;
//     contagem++;
//     Serial.println(contagem);

//   }
// }

// if (estadoAtualA != estadoAnteriorA || estadoAtualB != estadoAnteriorB)
// {
//   Serial.printf("%d   %d\n", estadoAtualA, estadoAtualB);
//   if(estadoAtualA == 1 && estadoAtualB == 1)
//   Serial.print("\n\n\n");
// }
// estadoAnteriorA = estadoAtualA;
// estadoAnteriorB = estadoAtualB;