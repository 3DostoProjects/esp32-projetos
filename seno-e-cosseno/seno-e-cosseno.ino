/*
 * Ondas seno e cosseno
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

/* Criando funções seno e cosseno na serial plotter */
/* Função de deslocamento angular */
/* y(t) = A.sin(wt+p) */
/* A=amplitude; w=angular_frequency; t=time; p=phase */
/* Exibe na Serial Plotter e uma versão simplificada na tela do display */


#include <TFT_eSPI.h>
TFT_eSPI tft = TFT_eSPI();


void setup() {
  Serial.begin(115200);
  delay(10);

  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);


  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString("Starting...", 10, 10, 2);
  delay(1000);
  tft.setTextColor(0x32EC);
  tft.drawString("Open Serial Plotter", 10, 35, 4);
  tft.drawFastHLine(25, 130, 220, 0x32EC);
  tft.drawFastVLine(35, 70,  70, 0x32EC); 
}  //end setup

void loop() {

  for (int t = 35; t < 242; t++) {   //O correto seria de 0 a 360 graus mas para aparecer na tela do display

    float y1 = 1.5 * sin((179 * PI / 180 * t) + 0);  //(1.5)amplitude;(179*PI/180*t)frequência;(+0)desloc./fase
    float y2 = 3 * sin((10 * PI / 180 * t) + 45);
    float y3 = 6 * sin((20 * PI / 180 * t) + 180);
    float y4 = 4 * cos((10 * PI / 180 * t) + 180);

    /* Monitor Serial e Plotter */
    Serial.print("SenY1:");
    Serial.print(y1);
    Serial.print(" ");
    Serial.print("SenY2:");
    Serial.print(y2);
    Serial.print(" ");
    Serial.print("SenY3:");
    Serial.print(y3);
    Serial.print(" ");
    Serial.print("CosY4:");
    Serial.print(y4);
    Serial.println(" ");

    /* Nem tente entender, somente para adequar ao display */
    tft.drawPixel(t, 4 * y4 + 100, TFT_YELLOW); 
    tft.drawPixel(t + 1, 4 * y4 + 101, TFT_YELLOW); //mesma que anterior +1 para engrossar a linha
    tft.drawPixel(t + 2, 4 * y4 + 102, TFT_ORANGE); //mesma que anterior +1 para engrossar a linha
    tft.drawPixel(t + 3, 4 * y4 + 103, TFT_ORANGE); //mesma que anterior +1 para engrossar a linha

    tft.drawPixel(t, 4 * y2 + 100, TFT_MAGENTA);
    tft.drawPixel(t + 1, 4 * y2 + 101, TFT_MAGENTA); //mesma que anterior +1 para engrossar a linha
    tft.drawPixel(t + 2, 4 * y2 + 102, TFT_BLUE);    //mesma que anterior +1 para engrossar a linha
    tft.drawPixel(t + 3, 4 * y2 + 103, TFT_BLUE);    //mesma que anterior +1 para engrossar a linha


    delay(100);


  }  //end for

  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString("Starting...", 10, 10, 2);
  tft.setTextColor(0x32EC);
  tft.drawString("Open Serial Plotter", 10, 35, 4);
  tft.drawFastHLine(25, 130, 220, 0x32EC);
  tft.drawFastVLine(35, 70,  70, 0x32EC);

}  //end loop
