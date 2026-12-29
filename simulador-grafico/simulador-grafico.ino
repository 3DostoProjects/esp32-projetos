/*
 * Simulador gráfico em tempo real
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

/* 
MODELO DE GRÁFICO PARA O MICROCONTROLADOR TTGO S3
   CPUs, GPUs, FPGAs e RTL personalizado dedicado em ASICs/SoCs
   
   Projeto: Simulador Gráfico 3DostoProjects
   Versão: v1.1
   Autor: Dostoiewsky Carvalho
   Data: 12/12/2022 
   Uso: veja o arquivo LICENSE.
*/

/* BIBLIOTECAS */
#include "TFT_eSPI.h"

/* INSTANCIANDO OBJETOS */
TFT_eSPI lcd = TFT_eSPI();
TFT_eSprite sprite = TFT_eSprite(&lcd);

/* CONSTANTES */
#define gray 0x6B6D
#define blue 0x0967
#define orange 0xC260
#define purple 0x604D
#define green 0x1AE9
#define ciano_azul 0x151C
#define verm_lar 0xF000

#define RIGHT 14  //botao de pausa

/* VARIÁVEIS GLOBAIS */
int values[24] = { 0 };
int values2[24] = { 0 };

int gw = 290;  //204   comprimento linhas eixo x
int gh = 102;  //102   comprimento linhas eixo y
int gx = 25;   //110   onde começa o grafico e a onda no eixo x
int gy = 144;  //144   onde começa o grafico e a onda no eixo y

//variaveis para os valores de corrente, maximo, minimo, speed e media
int curent = 0;
int Min = gh / 2;
int Max = gh / 2;
int average = 0;
int fps = 777;

//variaveis para o pisca (circulo verde)
unsigned long int tempoAnt1 = 0;
int cor = TFT_BLACK;
bool chave = 0;
bool ligado = 1;

/* PROTÓTIPO DAS FUNÇÕES */
//

/* FUNÇÃO VOID SETUP */
void setup(void) {

  pinMode(RIGHT, INPUT_PULLUP);

  Serial.begin(115200);
  lcd.init();
  lcd.fillScreen(TFT_BLACK);
  lcd.setRotation(1);

  sprite.createSprite(320, 170);
  sprite.setTextDatum(3);
  sprite.setSwapBytes(true);
  values[23] = gh / 2;
  analogReadResolution(10);

}  //end setup

/* FUNÇÃO VOID LOOP */
void loop() {

  while (digitalRead(RIGHT) == 0) { ligado = !ligado; };  //botao de pausa e liga/desliga o pisca

  //f_ke fps
  fps++;
  if (fps > 998) fps = 557;

  //f_ke curent
  curent = random(25, 65);
  values[23] = curent;

  //grafico
  for (int i = 0; i < 24; i++)
    values2[i] = values[i];

  //grafico
  for (int i = 23; i > 0; i--)
    values[i - 1] = values2[i];

  //media
  for (int i = 0; i < 24; i++)
    average = average + values[i];
  average = average / 24;

  //para armazenar os valores max e min
  //if (values[23] > Max) { Max = values[23]; }
  //if (values[23] < Min) { Min = values[23]; }

  sprite.fillSprite(TFT_BLACK);  //limpa a tela

  sprite.fillRoundRect(240, 12, 76, 16, 4, purple);  //(x, y, w, h, radius, color) retangulo roxo speed
  sprite.setTextColor(TFT_SILVER, purple);
  sprite.setTextColor(TFT_WHITE);
  sprite.drawString("SPEED:" + String(fps) + "fps", 243, 21);

  sprite.setTextColor(TFT_YELLOW, TFT_BLACK);
  sprite.drawString("ANALOG READINGS", gx + 10, 16, 2);
  sprite.drawString("Dostoiewsky", gx + 10, 30);
  sprite.setFreeFont();

  //bateria e corrente
  sprite.setTextColor(TFT_WHITE, TFT_BLACK);
  sprite.drawString("BAT:3." + String(average) + "V", gx + 155, 16);
  sprite.drawString("CUR:" + String(average * 2) + "mA", gx + 155, 26);

  //linhas verticais do grafico
  int num2 = 17;  //12 numero de linhas verticais de grafico
  for (int i = 1; i < num2; i++) {
    sprite.drawLine(gx + (i * 17), gy, gx + (i * 17), gy - gh, gray);
    //valores do eixo x
    if (i * 17 % 34 == 0)
      if (i * 2 < 10)
        sprite.drawString("0" + String(i * 2), gx + (i * 17) - 2, gy + 8);
      else
        sprite.drawString(String(i * 2), gx + (i * 17) - 3, gy + 8);
  }

  //linhas horizontais do grafico
  int num3 = 6;  //6 numero de linhas horizontais do grafico
  for (int i = 1; i < num3; i++) {
    sprite.drawLine(gx, gy - (i * 17), gx + gw, gy - (i * 17), gray);
    //valores do eixo y
    sprite.drawString(String(i * 17), gx - 16, gy - (i * 17));
  }

  //linhas brancas principais do eixo x e eixo y
  sprite.drawLine(gx, gy, gx + gw, gy, TFT_WHITE);
  sprite.drawLine(gx, gy, gx, gy - gh, TFT_WHITE);

  int num1 = 13;  //17  valor define o tamanho da onda eixo x
  for (int i = 0; i < 23; i++) {
    sprite.drawLine(gx + (i * num1), gy - values[i], gx + ((i + 1) * num1), gy - values[i + 1], verm_lar);
    sprite.drawLine(gx + (i * num1), gy - values[i] - 1, gx + ((i + 1) * num1), gy - values[i + 1] - 1, verm_lar);
  }

  //simula efeito de um pisca led no display
  if (ligado == 1) {  //condição para ligar/desligar o pisca pelo botao
    if (millis() - tempoAnt1 >= 500) {
      tempoAnt1 = millis();
      if (chave == 0) {
        cor = TFT_GREEN;
      }
      if (chave == 1) {
        cor = TFT_BLACK;
      }
      chave = !chave;
    }
    sprite.fillCircle(18, 22, 3, cor);
    sprite.drawCircle(18, 22, 7, cor);

  }  //end if ligado

  sprite.pushSprite(0, 0);

}  //end loop
