/*
 * Placa de jogos DostoLab
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

/************************************************************/
/* BIBLIOTECAS E PINOS DA PLACA DE DESENVOLVIMENTO DE JOGOS */
/************************************************************/
/* Libraries */
#include <TFT_eSPI.h>
/* Objects */
TFT_eSPI tft=TFT_eSPI();
/* Pins */
#include <Tone32.h>
#define BUZZER_PIN 19     //not necessary to declare as output in setup
#define BUZZER_CHANNEL 0
#define up 13     
#define left 12   
#define right 14  
#define down 27
#define fire 26   //red button
#define bJoy 25   //button joystick
#define fLed 33   //flash led
#define un 39     //analog and digital
#define up 36     //analog and digital
#define dig1 22   //only digital
#define dig2 23   //only digital
#define potx 35
#define poty 34
//touch pin  32   >> if(touchRead(32)<40){ }
/* Variables */
bool debounce1=0;
bool debounce2=0;
bool debounce3=0;
bool debounce4=0;
bool debounce5=0;
/* TFT DISPLAY 128X160 setup 2 (1.8") ST7735 *//*  
#Pins Setup:
#define TFT_MISO 5      // BLK D5
#define TFT_MOSI 2      // SDA D2
#define TFT_SCLK 15     // SCL D15
#define TFT_CS    17    // CS TX2      // Chip select control pin
#define TFT_DC    16    // DC RX2      // Data Command control pin
#define TFT_RST   4     // RES D4      // Reset pin (could connect to RST pin) */
/* TFT DISPLAY 240X240 setup 24 (1.3") ST7789 *//*  
#define TFT_MISO 17     //BLK    TX2
#define TFT_MOSI 2      //SDA
#define TFT_SCLK 15     //SCL
#define TFT_DC    16    //RX2 Data Command control pin 
#define TFT_RST   4     //Reset pin (could connect to RST pin) */
/* Functions */
void bip(); //bip bip
/**********************************************************/
/* SETUP */
void setup() {
  
  pinMode(up, INPUT_PULLUP);      //up
  pinMode(left, INPUT_PULLUP);    //left
  pinMode(right, INPUT_PULLUP);   //right
  pinMode(down, INPUT_PULLUP);    //down
  pinMode(fire, INPUT_PULLUP);    //fire
  pinMode(bJoy, INPUT_PULLUP);    //button joystick
  pinMode(fLed, OUTPUT);          //flash led
  pinMode(dig1, OUTPUT);          //digital 1
  pinMode(dig2, OUTPUT);          //digital 2
   
}
/**********************************************************/
/* LOOP */
void loop() {
  
  if(digitalRead(fire)==LOW)
  {
      if(debounce1==0)
      {
        debounce1=1;
        digitalWrite(fLed, !digitalRead(fLed));   //turn on and turn off flash led
        bip();                                    //two bips
      }
  } else debounce1=0;
   
  
} //end loop
/**********************************************************/
/* BIP BIP */
void bip()
{
  for(int i=0; i<7; i++)    //aumenta o tempo do bip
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
