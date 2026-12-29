/*
 * Jogo Stunt Car
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: o arquivo LICENSE vale só para a minha parte.
 * Há trechos de terceiros, creditados no README desta pasta.
 */

/****************************************************/
/*            Stunt Car Game, 240x240               */
/* 3DProjects, 23/01/2022  */
/* Usa apenas os pinos UP, LEFT, RIGHT, DOWN        */
/*            gameDevelopmentBoard                  */
/****************************************************/
/* Libraries */
#include <TFT_eSPI.h>
#include <Tone32.h>
#include "font_18.h"
#include "font_20.h"
#include "pinkcar.h"
#include "redcar.h"
#include "buum48.h"
#include "image240.h"
#include "gameover240.h"
#include "logo240.h"
/* Objects */
TFT_eSPI tft = TFT_eSPI();
/* Colors */
#define black 0x0000
#define white 0xFFFF
#define red  0xC0A2
#define pink 0xEDDD
#define purple 0xDAFB
#define blue1 0xA6DE
#define blue2 0x363C
#define green 0x5F25
#define yellow 0xDF60
#define ciano  0x0F37
#define gray 0x7BF0
/* Pins */
#define potx 34
#define poty 35
#define BUZZER_PIN 19  //not necessary to declare as output in setup
#define BUZZER_CHANNEL 0
#define fire 26
#define fLed 33
#define bJoy 25
#define touchPin 32
#define up 13     
#define left 12   
#define right 14  
#define down 27
#define bJoy 25   
/* Variables & Constants */
long int t=0;
int px=96;
int py=96;
int ex[5];
int ey[5]={-48, -96, -144, -192, -240};
bool debounce1=0;
bool debounce2=0;
bool debounce3=0;
bool debounce4=0;
int score=0;
bool gameRun=true;
int gameSpeed=700000;
int life=3;
/* Prototype of Functions */
void player_pot();
void player_but();
void enemy();
void check_score();
void check_collison();
void check_redcar();
void bip();
void bip_bip();
/****************************************************/
/* Setup */
void setup() {

  pinMode(up, INPUT_PULLUP);
  pinMode(left, INPUT_PULLUP);
  pinMode(right, INPUT_PULLUP);
  pinMode(down, INPUT_PULLUP);

  Serial.begin(115200);
  
  tft.init();
  tft.setRotation(3);
  tft.setSwapBytes(true);
  tft.fillScreen(black);

  tft.pushImage(0, 0, 240, 240, logo240);
  delay(1500);

  tft.pushImage(0, 0, 240, 240, image240);
  
  tone(BUZZER_PIN, NOTE_C4, 500, BUZZER_CHANNEL);
  noTone(BUZZER_PIN, BUZZER_CHANNEL);
  tone(BUZZER_PIN, NOTE_D4, 500, BUZZER_CHANNEL);
  noTone(BUZZER_PIN, BUZZER_CHANNEL);
  tone(BUZZER_PIN, NOTE_E4, 500, BUZZER_CHANNEL);
  noTone(BUZZER_PIN, BUZZER_CHANNEL);
  
  delay(3000);
  tft.fillScreen(black);
  /* Score */
  tft.drawString("Score:",0, 0, 2);
  tft.drawString("0", 42, 0, 2);
  /* Player */
  tft.pushImage(96, 96, 48, 48, redcar);
  /* Enemy */
  for(int n=0; n<5; n++)
    ex[n]=random(0,5)*48;
  tft.pushImage(ex[0], ey[0], 48, 48, pinkcar);

} // end setup
/****************************************************/
/* Loop */
void loop() {
  
 if(gameRun==true)
 {
    t++;
    if(t>gameSpeed)
    {
      t=0;
      enemy();
      check_redcar();
      check_collision();
      check_score();
    }
    player_but();
    //player_pot(); 
 }
} // end loop
/****************************************************/
                /* FUNCTIONS */
/****************************************************/
/* PotX & PotY */
void player_pot()
{
    int movx = map(analogRead(potx), 0, 4095, 0, 192);
    tft.fillRect(px, py, 48, 48, black);
    px = movx;
    tft.pushImage(px, py, 48, 48, redcar);

    int movy = map(analogRead(poty), 0, 4095, 0, 192);
    tft.fillRect(px, py, 48, 48, black);
    py = movy;
    tft.pushImage(px, py, 48, 48, redcar);
} // end player_pot
/****************************************************/
/* Buttons up, left, right, down */
void player_but()
{ 
  if(digitalRead(up)==LOW && py>-48)
  {
    if(debounce1==0)
    {
      debounce1=1;
      tft.fillRect(px, py, 48, 48, black);
      py = py-48;
      tft.pushImage(px, py, 48, 48, redcar);
    } 
  } else debounce1=0;
  
    if(digitalRead(down)==LOW && py<192)
    {
      if(debounce2==0)
      {
        debounce2=1;
        tft.fillRect(px, py, 48, 48, black);
        py = py+48;
        tft.pushImage(px, py, 48, 48, redcar);
      } 
    } else debounce2=0;

    if(digitalRead(left)==LOW && px>0)
    {
      if(debounce3==0)
      {
        debounce3=1;
        tft.fillRect(px, py, 48, 48, black);
        px = px-48;
        tft.pushImage(px, py, 48, 48, redcar);
      } 
    } else debounce3=0;

    if(digitalRead(right)==LOW && px<192)
    {
      if(debounce4==0)
      {
        debounce4=1;
        tft.fillRect(px, py, 48, 48, black);
        px = px+48;
        tft.pushImage(px, py, 48, 48, redcar);
      } 
    } else debounce4=0;
} // end player_but
/****************************************************/
/* Enemy */
void enemy()
{
  for(int n=0; n<5; n++)
  {
     if(ey[n]>-3)
     {
        tft.fillRect(ex[n], ey[n], 48, 48, black);
        ey[n]=ey[n]+48;
        tft.pushImage(ex[n], ey[n], 48, 48, pinkcar);
     } else ey[n]=ey[n]+48;

     if(ey[n]>=240)
     {
        ey[n]=0;
        ex[n]=random(0,5)*48;
        score++;
        gameSpeed=gameSpeed-2000;
        Serial.println(gameSpeed); 
        if(gameSpeed<=250000)
          {
            gameSpeed=250000;
          }  
     }
  }
} // end enemy
/****************************************************/
/* Update Score and Life */
void check_score()
{
  tft.setTextColor(white, black);
  tft.drawString("Score:",0, 0, 2);
  tft.drawString(String(score), 42, 0, 2);
  tft.drawString("Life:",0, 18, 2);
  tft.drawString(String(life), 32, 18, 2);
} // end check_score
/****************************************************/
/* Check Collision  */
void check_collision()
{
  for(int n=0; n<5; n++)
  {
    if(px==ex[n] && py==ey[n])
    {
        life--;
        tft.pushImage(px, py, 48, 48, buum48);
        py=192;
        px=96;
        tft.pushImage(px, py, 48, 48, redcar);
        bip_bip();
        if(life<=0)
        {
          life=0;
          gameRun=false;
          tft.pushImage(0, 0, 240, 240, gameover240);
          tft.setTextColor(black, white);
          tft.drawString("Credits: DostoiewskyCC++", 37, 218, 2);
        }
    } 
 } 
} // end check_collision
/****************************************************/
/* If the red car makes it to the top: life++  */
void check_redcar()
{
  if(py<=-48)
  {
    life++;
    py=192;
    px=random(0,5)*48;
    tft.pushImage(px, py, 48, 48, redcar);
    bip();
  }
} // end check_redcar
/****************************************************/
/* BIP */
void bip()
{
  for(int i=0; i<7; i++)
  {
    tone(BUZZER_PIN, NOTE_C5, 12, BUZZER_CHANNEL);
    noTone(BUZZER_PIN, BUZZER_CHANNEL);
  }    
} //end bip
/**********************************************************/
/* BIP BIP */
void bip_bip()
{
  for(int i=0; i<7; i++)
  {
    tone(BUZZER_PIN, NOTE_C5, 12, BUZZER_CHANNEL);
    noTone(BUZZER_PIN, BUZZER_CHANNEL);
  }
  delay(50);
  for(int i=0; i<7; i++)
  {
    tone(BUZZER_PIN, NOTE_C5, 12, BUZZER_CHANNEL);
    noTone(BUZZER_PIN, BUZZER_CHANNEL);
  }
} //end bip_bip
/**********************************************************/
