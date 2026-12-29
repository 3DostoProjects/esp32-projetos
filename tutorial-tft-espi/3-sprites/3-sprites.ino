/*
 * Tutorial da TFT_eSPI
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

/* PARTE 1: COMO CRIAR SPRITES */

#include <TFT_eSPI.h>
TFT_eSPI tft = TFT_eSPI();

TFT_eSprite img = TFT_eSprite(&tft);

int x = 0;

void setup() {

  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);

  img.createSprite(320, 170);

}


void loop() {
  img.fillScreen(TFT_BLACK);
  img.fillCircle(x, 36, 30, TFT_BLACK);
  x=x+1;
  img.fillCircle(x, 36, 30, TFT_RED);

  img.drawString(String(x),50, 100, 7);
  
  if(x>350) 
    x=0;

  img.pushSprite(0,0);
  
}
