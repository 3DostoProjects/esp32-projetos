/*
 * Jogo de Natal
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: o arquivo LICENSE vale só para a minha parte.
 * Há trechos de terceiros, creditados no README desta pasta.
 */

/* **** Christmas Game ***************
 *, 3DProjects
 * ******** 11/12/2021  *************/

/* BIBLIOTECAS */
#include <TFT_eSPI.h>
#include "angry48.h"
#include "ball48.h"
#include "font_20.h"
#include "noelangry.h"
#include "bell.h"

TFT_eSPI tft= TFT_eSPI();

/* CONSTANTES E VARIÁVEIS */
int px = 0;      // player X coordinate
int py = 192;    // player Y coordinate
int playerSize = 48;  // player measure

int debounce = 0;  // debounce for right button
int debounce2 = 0; // debounce for left button

int ex[2];  // enemy X coordinate
int ey[2] = {30, 3};  // enemy Y coordinate (30=started position to have the colison.  others enemy: 30-27=3, 3-27=-24, ...) 
int enemySize = 48;  // enemy measure

long t = 0;  // variable to simulate time
long gameSpeed = 600000; // to game speed
int score = 0;  // score

bool gameRun = true;  // variable to colision

/* PROTÓTIPO DAS FUNÇÕES */
void drawPlayer();
void drawEnemy();
void checkColision();

/*****************************************************/
/* SETUP */
void setup() {
  pinMode(0, INPUT_PULLUP);   // setting the left button
  pinMode(35, INPUT_PULLUP);  // setting the right button
  
  tft.init();
  tft.setRotation(0); //0=portrait, 1=landscape
  tft.setSwapBytes(true); // for image
  tft.fillScreen(TFT_BLACK);

  home_screen();        // openning screen
  
  tft.setFreeFont(&Rock_Salt_Regular_20);  // special font
  tft.drawString("Let's", 5, 105);  // string special font
  tft.drawString("  Play!", 5, 135);  // string special font
  delay(3000);
  tft.drawString("Christmas", 0, 105);  // string special font
  tft.drawString("  Game", 5, 135);  // string special font
  delay(2000);
  
  for (int n=0; n<2; n++)    // for all enemys
  ex[n] = random(0,3)*48;    // enemy X coordinate is random (we have 3 possible positions)
  
  tft.pushImage(ex[0], ey[0], enemySize, enemySize, ball48);  // (x, y, size , size, name) // print the image
  tft.pushImage(px, py, playerSize, playerSize, angry48);  // (x, y, size , size, name) // print the image
  tft.drawLine(0, 23, 135, 23, TFT_WHITE);    // (x1, y1, x2, y2, color) // draw a line below the score
  tft.drawString("SCORE:", 4, 4, 2);   // draw the score string
  
}  //end setup

/*****************************************************/
/* LOOP */
void loop() {
  if(gameRun == true)  // condition for game to continue
  {
      t++;
      if(t>gameSpeed)  // draws the enemy in a new position if (t) is greater than (gameSpeed)
      {
          drawEnemy();          
          t=0;
      }
      drawPlayer();
      checkColison();
  }
} //end loop

/*****************************************************/
/* FUNÇÕES */

/* Draw Player and move it to right and left without delay for button  */
void drawPlayer()
{
  /* Right button */
  if(digitalRead(35) == 0 && px < 87)    //  (px) for the player to stay within the screen area
    {
        if(debounce == 0)
        {
            debounce = 1;
            tft.fillRect(px, py, playerSize, playerSize, TFT_BLACK);    // delete the previous rectangle
            px = px+48;         // increments each time you press the button
            tft.pushImage(px, py, playerSize, playerSize, angry48);  // (x, y, size , size, name) // print the image
        } 
    } else debounce = 0;
    
    /* Left button */
    if(digitalRead(0) == 0 && px > 0)    //  (px) for the player to stay within the screen area
    {
        if(debounce2 == 0)
        {
            debounce2 = 1;
            tft.fillRect(px, py, playerSize, playerSize, TFT_BLACK);    // delete the previous rectangle
            px = px-48;         // increments each time you press the button
            tft.pushImage(px, py, playerSize, playerSize, angry48);  // (x, y, size , size, name) // print the image
        } 
    } else debounce2 = 0;
    
} //end drawPlayer

/*****************************************************/
/* Draw Enemy and move it randomly X */
void drawEnemy()
{
  for (int n=0; n<2; n++)
  {
      if(ey[n] > 3)  // only when in position > 3
      {
      tft.fillRect(ex[n], ey[n], enemySize, enemySize, TFT_BLACK);
      ey[n] = ey[n] + 27;
      tft.pushImage(ex[n], ey[n], enemySize, enemySize, ball48);  // (x, y, size , size, name) // print the image
      } else {
                ey[n] = ey[n] + 27;
             }
             
      if(ey[n]>=240)   // when enemy Y = 240 restart
      {
        ey[n] = 30;    // starting position (value to have the colison) 
        ex[n] = random(0,3)*48;  // enemy X coordinate is random (we have 3 possible positions)
        score++;    // increases the score
        gameSpeed = gameSpeed - 4000;  // to go faster and faster
        tft.drawString(String(score), 50, 4, 2);   // score value
        tft.drawString(String(gameSpeed), 80, 4, 2);   // speed value
      } 
  }
} //end drawEnemy

/*****************************************************/
/* To check the colision and end the game  */
void checkColison()
{
  for (int n=0; n<2; n++)   // for all enemys
  {
  
  if((px==ex[n] && py==ey[n]))  // if the coordinate equals the variable (gameRun) gonna false
  {
    gameRun = false;
    /* Just game over messages */
    tft.drawString("GAME OVER", 5, 24, 2);
    delay(1000);
    tft.setFreeFont(&Rock_Salt_Regular_20);  // special font
    tft.drawString("3Dosto     ", 0, 105);   // string special font
    tft.drawString("Projects", 5, 135);      // string special font
    }
  } //end for
} //end checkColison

/*****************************************************/
/* Openning screen - One time on setup  */
void home_screen()
{
  int time1 = 5;
  int x= 0, y=0;
  tft.pushImage(3, 15, 128, 128, bell);  // (x, y, size , size, name) // imprime a imagem
  tft.setFreeFont(&Rock_Salt_Regular_20);  // special font
  tft.drawString("3Dosto", 5, 180);  // string com fonte especial
  tft.drawString("Projects", 5, 210);  // string com fonte especial
  delay(3000);

    for(x=0; x<=80; x+=33){
      for(y=-1; y<=255; y++){    // for para deslocar no eixo y
          tft.fillCircle(x, y-1, 20, TFT_BLACK); // apaga o anterior
          tft.pushImage(x, y, 64, 64, noelangry);   // imprime o novo  
          delay(time1);        
      }tft.fillCircle(x, y-1, 20, TFT_BLACK);  // apaga o último após sair do "for"
 
    x+=33; //desloca no eixo x
      for(y=255; y>=-70; y--){    // for para deslocar no eixo y
          tft.fillCircle(x, y+1, 20, TFT_BLACK); // apaga o anterior
          tft.pushImage(x, y, 64, 64, noelangry);   // imprime o novo 
          delay(time1);         
      }tft.fillCircle(x, y+1, 20, TFT_BLACK);  // apaga o último após sair do "for"
    } //end for   
} // end home_screen

/*****************************************************/
