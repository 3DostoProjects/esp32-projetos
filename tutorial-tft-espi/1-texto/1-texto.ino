/*
 * Tutorial da TFT_eSPI
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

/* Na biblioteca arquivo TFT_eSPI.h tem as cores padrão por nome e hexadecimal */
/* Na biblioteca arquivo User_Setup.h tem as fontes padrão */
/* Seletor de cores RGB565: http://www.barth-dev.de/online/rgb565-color-picker/ */

#include <TFT_eSPI.h>
#include <SPI.h>

TFT_eSPI tft=TFT_eSPI();

int number = 0;   // variável para o contador

void setup() {
  tft.init();  //inicia
  tft.fillScreen(TFT_BLACK);  // cor de fundo da tela
  tft.setTextColor(TFT_YELLOW); // cor do texto
  tft.drawString("Hello Word!", 10, 10);      // resolução (135x210) (x,y)   // fonte 1
  tft.setTextColor(TFT_WHITE); //cor do texto
  tft.drawString("Get Started", 10, 25, 2);   // fonte 2
  tft.drawString("TTGO", 10, 50, 4);          // fonte 4

  tft.setTextColor(TFT_RED, 0x20EF);    // cor da fonte e do fundo

}

void loop() {
  
  tft.drawString(String(number), 30, 100, 7);   // fonte 7 apenas números  // como imprimir uma variável
  number++;
  delay(1000);
  

}
