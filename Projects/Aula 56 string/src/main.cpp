#include <Arduino.h>

char palavra[10] = "OLA MUNDO";
char palavra1[10] = "OLA MUNDO";

String palavra2 = "Hoje eh domingo";

void setup()
{
  Serial.begin(9600);
  Serial.println();
  Serial.println(palavra);
  Serial.println(palavra1);

  strcpy(palavra, "SENAI");

  if (strcmp(palavra, "SENAI") == 0) //! SE FOR IGUAL RETORNA 0
  {
    Serial.println("Sao inguais");
  }

  if (strncmp(palavra1, "OLA", 3) == 0) //! SE FOR IGUAL RETORNA 0
  {
    Serial.println("3 primeiras letras são semelhantes");
  }

  if (strstr(palavra1, "OLA") == 0) //! SE FOR IGUAL RETORNA 0
  {
    Serial.println("Palavra detectada");
  }

  Serial.println(palavra);

  Serial.println(" ");

  //! -----------------------------------------------------------------------------------

  Serial.println(palavra2.length());        //? Retorna o numero de letras da classe string(palavra)
  Serial.println(palavra2.charAt(6));       //? Retorna a 6 letra da palavra
  Serial.println(palavra2.substring(2, 6)); //? Retorna a 2 posição
  Serial.println(palavra2.indexOf('d'));      //? Retorna a primeira ocorrencia da letra escolhida na palavra ou frase
  Serial.println(palavra2.lastIndexOf('o'));  //? Retorna a ultima ocorrencia da letra escolhida na palavra ou frase

  if (palavra2.equals("Hoje eh domingo") == 1)
  {
    Serial.println("Sao inguais");
  }

  if (palavra2.equalsIgnoreCase("HojE eh DomingO") == 1)
  {
    Serial.println("Sao inguais(desconsiderando maiusculo e minusculo)");
  }

  if (palavra2.startsWith("Hoje") == 1)
  {
    Serial.println("Começa com HOJE");
  }

  if (palavra2.endsWith("mingo") == 1)
  {
    Serial.println("Acaba com MINGO");
  }

String valor = "55";

int valorNumerico = valor.toInt(); //! TENTA CONVERTER UMA "ESCRITA NUMERICA" EM UM NUMERO NORMAL

//? TRANSFORMA O VALOR DE UMA PARTE ESPECIFICA DA FRASE EM UM NUMERO INTEIRO

String valor1 = "valor = 50";

int tamanho = valor1.length(); //* MEDIR O TAMANHO
String Extracao = valor1.substring(8, tamanho); //* EXTRAIR O NUMERO DE UMA POSIÇÃO ESPECIFICA DO TEXTO

Serial.println(" ");

int numero = Extracao.toInt();//* TRANSFROMA O CONTEUDO EM INTEIRO 
Serial.println(numero * 2);//* PRECISO MESMO COMENTAR?


//!  CONTINUANDO

palavra2.toLowerCase();//*TRANSFORMA TODA A PALAVRA EM LETRA MINUSCULA
Serial.println(palavra2);
palavra2.toUpperCase();//* MESMA COISA SÓ QUE MAIUSCULA 
Serial.println(palavra2);

String textoLed = "led = ON";
Serial.println(textoLed);
textoLed.replace("ON" , "OFF");
Serial.println(textoLed);

String novaFrase = "TEXTO         ";//*RETIRA ESPAÇOS VAZIOS NO FIM DO TEXTO
novaFrase.trim();

novaFrase.concat("adicionado"); 
Serial.println(novaFrase);

}
void loop()
{
}
