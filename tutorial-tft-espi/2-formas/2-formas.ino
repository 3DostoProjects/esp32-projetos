/*
 * Tutorial da TFT_eSPI
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

/* Display 135x240 */

#include <TFT_eSPI.h>
#include <SPI.h>

TFT_eSPI tft = TFT_eSPI();

int number = 0;

void setup() {
  tft.init();
  tft.fillScreen(TFT_BLACK);

/* Desenhando um Pixel */
  tft.drawPixel(77, 120, TFT_RED);   // (x,y, cor)
  tft.drawPixel (80, 127, TFT_GREEN);

/* Desenhando uma linha */
  tft.drawLine(0,0, 100,100, TFT_WHITE);   // (coordenadas(x,y) do primeiro ponto, coordenadas(x,y) do segundo ponto, cor)
  tft.drawLine(100,100, 100,0, TFT_GREEN);
  tft.drawLine(100,0, 0,0, TFT_MAGENTA);

/* Desenhando um cículo */
  tft.drawCircle(30, 50, 20, TFT_YELLOW); // (coordenadas(x,y) do centro, raio, cor)
  tft.fillCircle(30, 50, 15, TFT_GREEN);  //  círculo com preenchimento de cor

/* Desenhando um retângulo */

  tft.drawRect(0, 140, 100, 50, TFT_WHITE);     // (ponto superior esquerdo(x,y), comprimento, altura, cor)
  tft.fillRect(75, 200, 40, 40, TFT_YELLOW);    //  retângulo com preenchimento de cor

} // end setup

void loop() {

/* Escrevendo uma string */
  tft.setTextColor(TFT_WHITE, 0x20EF);      // cor do texto e do fundo
  tft.drawString("TTGO", 10, 90, 4);   //(string, x, y, fonte)
/* Contador */
  tft.setTextColor(TFT_RED, TFT_BLACK);   // cor do texto e do fundo
  tft.drawString(String(number), 10, 180, 7);   //(string, x, y, fonte)
  number++;
  delay(1000);

  
  
  

}
