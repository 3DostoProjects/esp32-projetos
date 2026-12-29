/*
 * Jogo Perdido no Espaço
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: o arquivo LICENSE vale só para a minha parte.
 * Há trechos de terceiros, creditados no README desta pasta.
 */

/**************************************************************/
/*        TFT 160x128 ESP32 - 3DProjects, 23/12/2021          */
/* ASTRONAUTA TENTA IMPEDIR OS ROVERS E NAVES DE ATRAVESSAREM */
/*                        A TELA                              */ 
/**************************************************************/
/* Libraries */
#include <TFT_eSPI.h>
#include <Tone32.h>        //buzzer
#include "ship.h"
#include "astronaut.h"
#include "rover.h"
#include "buum27.h"
#include "buumBack.h"
#include "logoGrande.h"
#include "font_20.h"
#include "universe.h"
#include "astronaut128.h"
/* Objects */
TFT_eSPI tft = TFT_eSPI();
/* Pins */
#define potx 34           //analog pin X joystick
#define poty 35           //analog pin Y joystick
#define BUZZER_PIN 19     //not necessary to declare as output in setup
#define BUZZER_CHANNEL 0
#define fire 26
#define fLed 33
/* Variables */
int px=80;                //X player astronaut
int py=64;                //Y player astronaut

int sx[50];               //X stars background
int sy[50];               //Y stars background

int ex_down[3];                   //X enemy down ship
int ey_down[3]={160, 192, 224};   //Y enemy down ship

int ex_left[5]={160, 192, 224, 256, 288};   //X enemy left rover
int ey_left[5];                             //Y enemy left rover

bool gameRun=true;       //to game run
int gameSpeed=50000;     //speed of the game
int life=5;              //player lifes
int score=0;             //score 

unsigned long t=0;
bool debounce1=0;       //button fire
int frames=4;           //universe gif
/* Functions */
void player();
void background();      //stars
void enemy_down();      //ship
void enemy_left();      //rover
void checkCollision();
void drawScore();       //update the score on the screen
void gif();             //animation gif when starting
void bip();
/**************************************************************/
/* Setup */
void setup() {

  pinMode(fire, INPUT_PULLUP);
  pinMode(fLed, OUTPUT);
  Serial.begin(115200); //player coordinates (X,Y) 
      
  tft.init();
  tft.setRotation(3);        //landscape
  tft.fillScreen(TFT_BLACK);
  tft.setSwapBytes(true);    //for images
  /* Logo */
  tft.pushImage(0, 0, 160, 128, logoGrande);
  delay(2000);
  
  tft.fillScreen(TFT_BLACK);
  
  /* Draw a star background */
  for(int s=0;s<50;s++){
    tft.drawPixel(sx[s], sy[s], TFT_BLACK);
    sx[s]=random(0,16)*10;
    sy[s]=random(0,12)*10;
    tft.drawPixel(sx[s], sy[s], 0x8F5D); 
  } 
  /* Starting */
  tft.pushImage(0,0, 160, 128, astronaut128);
  delay(2000);
  /* Repeat GIF 6 times */
  for(int z=0; z<6; z++)
  {
  gif();         
  }
  /* Bip */
  tone(BUZZER_PIN, NOTE_C5, 12, BUZZER_CHANNEL);
  noTone(BUZZER_PIN, BUZZER_CHANNEL);
  /* Draw score an lifes */
  tft.fillScreen(TFT_BLACK);
  tft.drawString("Score: ", 1, 1, 1);
  tft.drawString(String(score), 36, 1, 1);
  tft.drawString("Life: ", 1, 10, 1);
  tft.drawString(String(life), 30, 10, 1);
  /* Starting posicion of the astronaut */
  tft.pushImage(80,64, 32, 32, astronaut);
  
} //end setup
/**************************************************************/
/* Loop */
void loop() {
  
  if(gameRun==true)
  { 
    t++;
    if(t>gameSpeed)
    {
        drawScore();
        background();
        enemy_down();
        if(gameRun==true)   //artificio para quando o jogo terminar essa linha não ser executada
        {
          enemy_left();
        }
        if(gameRun==true)   //artificio para quando o jogo terminar essa linha não ser executada
        {
          player();
        }
                
        /* Show player coordinates */
        Serial.printf("Eixo X: %d \n", px);
        Serial.printf("Eixo Y: %d \n", py);
        Serial.println("----");
        
        t=0;
    }
   
  checkCollision();
  
   } //if gamerRun
   
 /* f_LED AND BIP BIP */
  if(digitalRead(fire)==LOW)
  {
      if(debounce1==0)
      {
        debounce1=1;
        digitalWrite(fLed, !digitalRead(fLed));
        bip();
      }
  } else debounce1=0;  

 
 } //end loop
/**************************************************************/
/* Player with joystick */ 
void player()
{
      int movx = map(analogRead(potx), 0, 4095, 0, 128);
      tft.fillRect(px, py, 32, 32, TFT_BLACK);
      px=movx;
      tft.pushImage(px, py, 32, 32, astronaut);

      int movy = map(analogRead(poty), 0, 4095, 0, 96);
      tft.fillRect(px, py, 32, 32, TFT_BLACK);
      py=movy;
      tft.pushImage(px, py, 32, 32, astronaut);  
}  //end player
/**************************************************************/
/* Draw a randomic star background */
void background()
{
  for(int s=0;s<50;s++){
    tft.drawPixel(sx[s], sy[s], TFT_BLACK);    //apaga as estrelas
    sx[s]=random(0,16)*10;                     //16posiçõesx10=160px
    sy[s]=random(0,12)*10;                     //12posiçõesx10=120px
    tft.drawPixel(sx[s], sy[s], 0x8F5D);       //desenha as estrelas 
    } 
} //end background
//------------------------------------------------------------------------
/* Enemies ships */
void enemy_down()
{
  for(int n=0; n<3; n++)  //number of enemies
  {
    if(ey_down[n]<=128)   //Y posição inicial
    {
      tft.fillRect(ex_down[n], ey_down[n], 32, 32, TFT_BLACK);  //apaga o anterior
      ey_down[n]=ey_down[n]-1;                                  //anda um pixel
      tft.pushImage(ex_down[n], ey_down[n], 32, 32, ship);      //desenha o atual
    } else ey_down[n]=ey_down[n]-1; 

    if(ey_down[n]<=-32)       //Y quando sair da tela
    {
      ey_down[n]=128;         //volta para o começo
      ex_down[n]=random(0, 5)*32;     //5 posições X aleatórias em intervalos de 32px
      life--;                         //quando passar diminui uma vida
      /* Bip */
      tone(BUZZER_PIN, NOTE_C5, 12, BUZZER_CHANNEL);
      noTone(BUZZER_PIN, BUZZER_CHANNEL);
    }
  } //end for

    if(life<=0)                         //se as vidas acabarem
  {
    life=0;                             //para valor não ficar negativo
    gameRun=false;                      //para o jogo parar
    tft.fillScreen(TFT_BLACK);
    tft.pushImage(0, 0, 160, 128, buumBack);   //imagem de explosão final
    /* Sound of end game */
    tone(BUZZER_PIN, NOTE_G4, 100, BUZZER_CHANNEL);  
    tone(BUZZER_PIN, NOTE_B4, 80, BUZZER_CHANNEL);
    tone(BUZZER_PIN, NOTE_C5, 100, BUZZER_CHANNEL);
    tone(BUZZER_PIN, NOTE_A4, 80, BUZZER_CHANNEL);
    tone(BUZZER_PIN, NOTE_F4, 280, BUZZER_CHANNEL);
    noTone(BUZZER_PIN, BUZZER_CHANNEL);
    delay(1000);
    tft.drawString("Score: ", 1, 1, 2);        
    tft.drawString(String(score), 42, 1, 2);
    delay(1500);
    tft.drawString("Thanks:", 1, 54, 2);
    tft.drawString("God", 1, 72, 2);
    tft.drawString("Credits:", 1, 90, 2);
    tft.drawString("DostoiewskyCC", 1, 108, 2);
  }
  
} //end enemy_down
//------------------------------------------------------------------------
/* Enemies rovers */          /* praticamente igual ao comentado acima */
void enemy_left()
{
  for(int n=0; n<3; n++)  //number of enemies
  {
    if(ex_left[n]<=128)
    {
      tft.fillRect(ex_left[n], ey_left[n], 32, 32, TFT_BLACK);
      ex_left[n]=ex_left[n]-1;   //32
      tft.pushImage(ex_left[n], ey_left[n], 32, 32, rover);
    } else ex_left[n]=ex_left[n]-1;  //32

    if(ex_left[n]<=-32)
    {
      ex_left[n]=128;
      ey_left[n]=random(0, 4)*32;
      life--;
       /* Bip */
      tone(BUZZER_PIN, NOTE_C5, 12, BUZZER_CHANNEL);
      noTone(BUZZER_PIN, BUZZER_CHANNEL);
    }
  } //end for
  
  if(life<=0) 
  {
    life=0;
    gameRun=false;
    tft.fillScreen(TFT_BLACK);
    tft.pushImage(0, 0, 160, 128, buumBack);
    /* Sound of end game */
    tone(BUZZER_PIN, NOTE_G4, 100, BUZZER_CHANNEL);
    tone(BUZZER_PIN, NOTE_B4, 80, BUZZER_CHANNEL);
    tone(BUZZER_PIN, NOTE_C5, 100, BUZZER_CHANNEL);
    tone(BUZZER_PIN, NOTE_A4, 80, BUZZER_CHANNEL);
    tone(BUZZER_PIN, NOTE_F4, 280, BUZZER_CHANNEL);
    noTone(BUZZER_PIN, BUZZER_CHANNEL);
    delay(1000);
    tft.drawString("Score: ", 1, 1, 2);
    tft.drawString(String(score), 42, 1, 2);
    delay(1500);
    tft.drawString("Thanks:", 1, 54, 2);
    tft.drawString("Eric", 1, 72, 2);
    tft.drawString("Credits:", 1, 90, 2);
    tft.drawString("DostoiewskyCC", 1, 108, 2);
    
  }
  
} //end enemy_down
//------------------------------------------------------------------------
/* Check collision player */
void checkCollision()
{  /* Quando o astronauta bater no rover */
   for(int n=0;n<3;n++)       //são três rovers
   {
       if((px+32>=ex_left[n]) && (px+32<=ex_left[n]+32) && (py>=ey_left[n]) && (py<=ey_left[n]+32)) //se essas linhas se encontrarem
         {
            tft.pushImage(ex_left[n], ey_left[n], 27, 27, buum27);          //chama buum27
            ex_left[n]=160;                                                 //reposiciona enemy Y inicio
            ey_left[n]=random(0,4)*32; 
            
           
            score++;                           //soma um ponto
            gameSpeed=gameSpeed-400;           //velocidade aumenta
            if(gameSpeed<=600)                //velocidade máx=1000 para não ficar impossível de jogar
              {
                gameSpeed=600;
              }
                       
         }
     }  
    /* Quando o astronauta bater na nave */ 
    for(int n=0;n<3;n++)      //são três naves
    {
       if((px>=ex_down[n]) && (px<=ex_down[n]+32) && (py>=ey_down[n]))      //se essas linhas se encontrarem
         {
            tft.pushImage(ex_down[n], ey_down[n], 27, 27, buum27);          //chama buum27
            ey_down[n]=128;
            ex_down[n]=random(0, 5)*32;

            score++;
         }
   } //end for
   
} //end cheCollison
//------------------------------------------------------------------------
/* Draw Score and Lifes */   
void drawScore()  /* Função para atualizar o score e lifes sempre */
{
tft.setTextColor(TFT_WHITE, TFT_BLACK);
tft.drawString("Score: ", 1, 1, 1);
tft.drawString(String(score), 36, 1, 1);
tft.drawString("Life: ", 1, 10, 1);
tft.drawString(String(life), 30, 10, 1);
} //end drawScore
//------------------------------------------------------------------------
/* Draw gif when starting */
void gif()    
{
      for(int i=0;i<frames;i++)
      {
      delay(20);
      tft.pushImage(0, 0,animation_width  , animation_height, universe[i]);     
      }
} //end gif
//------------------------------------------------------------------------
/* BIP BIP */
void bip()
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
    
} //end bip
/**********************************************************/
