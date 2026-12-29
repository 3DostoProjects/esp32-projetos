/*
 * Jogo Perdido no Espaço
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: o arquivo LICENSE vale só para a minha parte.
 * Há trechos de terceiros, creditados no README desta pasta.
 */

/* *****************************************************************
 *  LOST IN SPACE GAME
 *  3DProjects 
 *  19/12/2021
 * ****************************************************************/
/* Libraries */
#include <TFT_eSPI.h>
TFT_eSPI tft = TFT_eSPI();

#include "ship27.h"
#include "enemy27.h"
#include "bulet.h"
#include "ebullet.h"
#include "buum27.h"
#include "logo.h"
#include "font_18.h"
#include "font_20.h"
#include "buumBack.h"
/* Variables */
int sx[50];                             //X stars
int sy[50];                             //Y stars

int px = 0;                             //X player
int py = 213;                           //Y player

int ex[5];                              //X enemies
int ey[5]={24, -3, -30, -57, -84};      //Y enemies

int fx=10;                              //X shot
int fy = 186;                           //Y shot

long int t=0;                           //for delay

bool gameRun = true;
int gameSpeed = 500000;
int score = 0;

int debounce=0;
int debounce2=0;
/* Constants */
const int b_left = 0;
const int b_right = 35;
/* Functions */
void background();
void player();
void enemy();
void checkFire();
void checkCollision();
void fire();               //shot
//------------------------------------------------------------------------
/* Setup */
void setup() {
    
  pinMode(b_left, INPUT_PULLUP);
  pinMode(b_right, INPUT_PULLUP);

  tft.init();
  tft.fillScreen(TFT_BLACK);
  tft.setRotation(0); // Set the display image orientation to 0, 1, 2 or 3
  tft.setSwapBytes(true);
/* Logo */
  tft.pushImage(0,0, 135, 240, logo);
  delay(2000);
  
  tft.fillScreen(TFT_BLACK);
/* Starting */
  tft.setFreeFont(&Rock_Salt_Regular_20);  // special font
  tft.drawString("Let's", 5, 105);  // string special font
  tft.drawString("  Play!", 5, 135);  // string special font
  delay(2000);
  tft.drawString("Lost", 0, 105);  // string special font
  tft.drawString("in Space", 5, 135);  // string special font
/* Draw Background */
  for(int s=0;s<50;s++){
    tft.drawPixel(sx[s], sy[s], TFT_BLACK);
    sx[s]=random(0,14)*10;
    sy[s]=random(0,24)*10;
    tft.drawPixel(sx[s], sy[s], 0x8F5D);}
  delay(3000);

  tft.fillScreen(TFT_BLACK);
/* Score and Line */
  tft.drawString("SCORE: ", 4, 4, 2);
  tft.drawLine(0, 23, 135, 23, TFT_WHITE);
  tft.pushImage(px, py, 27, 27, ship27);
/* Enemy */
  for(int n=0; n<5; n++)
      ex[n]=random(0,5)*27;
  tft.pushImage(ex[0], ey[0], 27, 27, enemy27);
  
                       
} //end setup
//------------------------------------------------------------------------
/* Loop */
void loop() {

  if(gameRun == true)
  {
      t++;
      if(t>gameSpeed)
        {
          background();
          enemy();
          fire();
          checkFire();
          t=0;
        } 
      
            
     player();
     checkCollision();
     
  } //if gameRun 
  
  
} //end loop
//------------------------------------------------------------------------
/* Draw a randomic background */
void background()
{
  for(int s=0;s<50;s++){
    tft.drawPixel(sx[s], sy[s], TFT_BLACK);
    sx[s]=random(0,14)*10;
    sy[s]=random(0,24)*10;
    tft.drawPixel(sx[s], sy[s], 0x8F5D); 
    } 
} //end background
//------------------------------------------------------------------------
/* Player ship */
void player()
{
  if(digitalRead(b_left) == LOW && px>0 )
  {
    if(debounce==0)
    {
      debounce=1;
      tft.fillRect(px, py, 27, 27, TFT_BLACK);
      px=px-27;
      tft.pushImage(px, py, 27, 27, ship27);
    }
  } else debounce=0;

  if(digitalRead(b_right) == LOW && px<108)
  {
    if(debounce2==0)
    {
      debounce2=1;
      tft.fillRect(px, py, 27, 27, TFT_BLACK);
      px=px+27;
      tft.pushImage(px, py, 27, 27, ship27);
    }
  } else debounce2=0;
  
} //end player
//------------------------------------------------------------------------
/* Enemies ships */
void enemy()
{
  for(int n=0; n<5; n++)
  {
    if(ey[n]>-3)
    {
      tft.fillRect(ex[n], ey[n], 27, 27, TFT_BLACK);
      ey[n]=ey[n]+27;
      tft.pushImage(ex[n], ey[n], 27, 27, enemy27);
    } else ey[n]=ey[n]+27;

    if(ey[n]>=240)
    {
      ey[n]=24;
      ex[n]=random(0, 5)*27;
      score++;
      gameSpeed=gameSpeed-2000;
      tft.drawString(String(score), 50, 4, 2);
    }
  } //end for
} //end enemy
//------------------------------------------------------------------------
/* Shots */
void fire()
{
     if(fy<213)
       {
         tft.fillRect(fx, fy, 7, 7, TFT_BLACK);
         fy=fy-27;
         tft.pushImage(fx, fy, 7, 7, ebullet);
       } else  fy=fy-27;
   
   
     if(fy<=24)
       {
        tft.fillRect(fx, fy, 7, 7, TFT_BLACK);
        fy=213;
        fx=px+10;
       }
  
} //end fire   
//------------------------------------------------------------------------
/* Check if the shot hit the enemy */
 void checkFire()     
 {
     for(int n=0;n<5;n++)
     {
          if(fx==(ex[n]+10) && fy==ey[n])                         //como tiro 7x7 e enemy 27x27 logo fx=ex+10
          {
            tft.pushImage(ex[n], ey[n], 27, 27, buum27);          //chama buum27
            ey[n]=24;                                             //reposiciona enemy Y inicio
            ex[n]=random(0,5)*27;                                 //reposiciona enemy X aleatório                             
          }
     }
} //end collisionFire
//------------------------------------------------------------------------
/* Check if the enemy ship hit the player */
void checkCollision()
{
   for(int n=0;n<5;n++)
   {
       if(px==ex[n] && py==ey[n])
         {
           gameRun=false;
           tft.pushImage(0, 0, 135, 240, buumBack);
           delay(1000);
           tft.drawString("SCORE: ", 4, 4, 2);
           tft.drawString(String(score), 50, 4, 2);
           delay(1500);
           tft.drawString("Credits:", 4, 200, 2);
           tft.drawString("DostoiewskyCC", 4, 220, 2);
         }
   }
} //end cheCollison
//------------------------------------------------------------------------
//------------------------------------------------------------------------
  //#include <TFT_eSPI.h>
  //TFT_eSPI tft = TFT_eSPI();

  //tft.init();
  //tft.fillScreen(TFT_BLACK);
  //tft.setRotation(0); // Set the display image orientation to 0, 1, 2 or 3
  //tft.getRotation(void);      // Read the current rotation
  //tft.invertDisplay(0);  // Tell TFT to invert all displayed colours
  //tft.setSwapBytes(true);

  //tft.drawPixel(90, 200, TFT_WHITE);
  //tft.setTextColor(TFT_YELLOW, TFT_BLUE);
  //tft.drawString("4EVER", 5, 28, 4);              // Draw string using current font

  //tft.fillRect(x, y, w, h, color);
  //tft.drawRect(x, y, w, h, color);
  //tft.fillRoundRect(15, 20, 100, 40, 15, TFT_RED);  //(x, y, w, h, radius, color)
  //tft.fillCircle(x, y, r, color);
  //tft.drawCircle(x, y, r, color);
  //tft.drawEllipse(50, 30, 50, 20, TFT_YELLOW);  //(x, y, rx, ry, color)
  //tft.drawFastVLine(50, 100, 70, TFT_RED);  //(x, y, h, color)
  //tft.drawFastHLine(40, 160, 70, TFT_WHITE); //(x, y, w, color)
  //tft.drawLine(0, 24, 135, 24, TFT_YELLOW);  //(xs, ys, xe, ye, color);
  //tft.fillTriangle(50, 70, 80, 100, 20, 100, TFT_GREEN);     // (x1, y1, x2, y2, x3, y3, color);
  
  //tft.setCursor(x, y),         // Set cursor for tft.print()
  //tft.setCursor(x, y, font);   // Set cursor and font number for tft.print()
  //tft.setTextSize(size);
  //tft.setTextColor(color);
  //tft.setTextColor(color font, color back); 
  
  //tft.setTextColor(TFT_RED);
  //String frase="casa";
  //tft.drawString(String(frase), 10, 150, 4);
  //int number= 9;
  //tft.drawString(String(number), 10, 170, 7); 
  //tft.drawString("frase", 50, 20, 4);
  //tft.drawCentreString(frase, 50, 50, 4);  // Deprecated, use setTextDatum() and drawString()
  //tft.drawRightString(frase, 50, 80, 4);   // Deprecated, use setTextDatum() and drawString()
 //------------------------------------------------------------------------
