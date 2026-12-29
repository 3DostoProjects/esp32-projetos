/*
 * Tutorial da TFT_eSPI
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

/* PARTE 2: COMO CRIAR SPRITES COM TRANSPARÊNCIA */

/*Bibliotecas*/
#include "ship.h"

#include <TFT_eSPI.h>
TFT_eSPI tft = TFT_eSPI();
TFT_eSprite shipSprite = TFT_eSprite(&tft);
TFT_eSprite backgroundSprite = TFT_eSprite(&tft);
TFT_eSprite txtSprite = TFT_eSprite(&tft);

/*Pinos e Constantes*/
#define violeta 0x513B
int x = 0;


/*Setup*/
void setup() {
  tft.init();
  tft.setRotation(1);
  tft.setSwapBytes(true);
  tft.fillScreen(violeta);

  backgroundSprite.createSprite(320, 170);
  shipSprite.createSprite(96, 96);
  txtSprite.createSprite(100, 100);
  txtSprite.setTextColor(TFT_GOLD, TFT_BLACK);
  shipSprite.setSwapBytes(true);
  shipSprite.pushImage(0, 0, 96, 96, space_ship);
  shipSprite.pushSprite(x, 10, TFT_BLACK);  //retira o fundo
   
} //end setup

/*Loop*/
void loop() {
  backgroundSprite.fillSprite(violeta);
  txtSprite.fillSprite(TFT_BLACK);
  txtSprite.drawString(String(x), 0, 0, 7);
    
  shipSprite.pushImage(0, 0, 96, 96, space_ship);
  shipSprite.pushToSprite(&backgroundSprite, x, 30, TFT_BLACK);
  txtSprite.pushToSprite(&backgroundSprite, 120, 60, TFT_BLACK);
  
  backgroundSprite.pushSprite(0, 0);
  x++;
  
  if(x>320)
    x=-96;

} //end loop
