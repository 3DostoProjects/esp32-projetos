/*
 * Placa de jogos DostoLab
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

/********************************************************************/
/*   TESTE DE FUNCIONAMENTO DA PLACA DE DESENVOLVIMENTO DE JOGOS    */
/*         3DProjects, 07/01/2022          */
/********************************************************************/
/* Libraries */
#include <TFT_eSPI.h>
#include <Tone32.h>
/* Objects */
TFT_eSPI tft = TFT_eSPI();
/* Colors */
#define rosa 0xEDDD
#define roxo 0xDAFB
#define azul1 0xA6DE
#define azul2 0x363C
#define amarelo 0xDF60
#define ciano  0x0F37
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
/* Variables */
unsigned long int time1 = 0;
unsigned long int time2 = 0;
unsigned long int time3 = 0;
unsigned int t=0;
int color[6] = {TFT_YELLOW, rosa, roxo, ciano, TFT_GREEN, TFT_RED}; //colors for moving bar
int i=0;                                                            //for vetor of colors
int x=0;                                                            //X position bar
int count=0;                                                        //counter           
/* Functions */
void bip();
void minibip();
void draw();    /* Draw a bar in moviment that change colors */
/**********************************************************/
/* SETUP */
void setup() {

  pinMode(fLed, OUTPUT);
  pinMode(fire, INPUT_PULLUP);
  digitalWrite(fLed, LOW);
  pinMode(up, INPUT_PULLUP);      
  pinMode(left, INPUT_PULLUP);    
  pinMode(right, INPUT_PULLUP);   
  pinMode(down, INPUT_PULLUP);    
  pinMode(bJoy, INPUT_PULLUP);    

  Serial.begin(115200);
  
  tft.init();
  tft.setRotation(3);
  /* Starting */
  tft.fillScreen(TFT_BLACK);
  tft.drawString("Testing ...", 2, 2, 1);
  delay(500);
  tft.drawString("Game", 2, 25, 2);
  tft.drawString("Development", 2, 45, 2);
  tft.drawString("BOARD", 2, 65, 2);
  delay(1000);
  /* Starting: Rectanges and Fixed Texts */
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(rosa);  //0xEDDD rosa    
  tft.drawRoundRect(1, 2, 158, 30, 10, roxo);  //0xDAFB roxo
  tft.drawString("Measures", 25, 6, 4);
  tft.drawRoundRect(1, 41, 158, 29, 10, roxo);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawString("Coordinates (x, y)", 27, 37, 1);
  tft.drawRoundRect(1, 79, 158, 29, 10, roxo);
  tft.drawString("Touch Pin & Led", 30, 76, 1);
  tft.drawLine(80, 50, 80, 60, rosa);
}  //end setup
/**********************************************************/
/* LOOP */
void loop() {
  /* Touch and Led */
  if(millis()-time3>250){
      time3=millis();
      if (touchRead(touchPin) < 30) {
      digitalWrite(fLed, HIGH);
      tft.setTextColor(rosa, TFT_BLACK);
      tft.drawString("LED ON ", 87, 86, 2);
      tft.fillCircle(75, 93, 5, TFT_GREEN);

    } else {
      digitalWrite(fLed, LOW);
      tft.setTextColor(rosa, TFT_BLACK);
      tft.drawString("LED OFF", 87, 86, 2);
      tft.fillCircle(75, 93, 5, TFT_RED);
    }
  } 
    /* Button fire and buzzer */
    if (digitalRead(fire) == LOW) {
    tft.setTextColor(azul1, TFT_BLACK);
    tft.drawString("BUZZER  ", 87, 86, 2);
    tft.fillCircle(75, 93, 5, azul2);
    bip();
    delay(1000);
  }
  /* Coordinates in Serial */
  if (millis() - time1 > 1000) {
    time1 = millis();
    Serial.printf("X coordinate: %d \n", analogRead(potx));
    Serial.printf("Y coordinate: %d \n", analogRead(poty));
    Serial.printf("Touch pin:    %d \n", touchRead(touchPin));
    Serial.println("-----------");
  }
  /* Coordinates and touch in TFT */
  if (millis() - time2 > 300) {
    time2 = millis();
    tft.setTextColor(0xEDDD, TFT_BLACK);
    tft.drawString("      ", 35, 46, 2);
    tft.drawString(String(analogRead(potx)), 35, 46, 2);
    tft.drawString("      ", 90, 46, 2);
    tft.drawString(String(analogRead(poty)), 90, 46, 2);
    tft.setTextColor(0xEDDD, TFT_BLACK);
    tft.drawString(String(touchRead(touchPin)), 35, 86, 2);
  }
  /* Buttons an buzzer */
  if(digitalRead(up)==LOW) minibip();
  if(digitalRead(left)==LOW) minibip();
  if(digitalRead(right)==LOW) minibip();
  if(digitalRead(down)==LOW) minibip();
  if(digitalRead(bJoy)==LOW) minibip();
 
  t++;
  if(t>70000)
  {
    draw();
    t=0;
  }
} //end loop
/**********************************************************/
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
/* miniBIP */
void minibip()
{
    tone(BUZZER_PIN, NOTE_C5, 12, BUZZER_CHANNEL);
    noTone(BUZZER_PIN, BUZZER_CHANNEL);
} //end bip
/**********************************************************/
/* Draw a bar in moviment that change colors */
void draw()
{
    i++;   //for color
    count++; //to count
    tft.setTextColor(azul1, TFT_BLACK);   
    tft.drawString(String(count), 35, 114, 1);
    tft.fillRect(x, 124, 16, 2, TFT_BLACK);
    x=x+16;      //move rectangle                                      
    tft.fillRect(x, 124, 16, 2, color[i]); //move and change color
        
    if(x>150) x=-16;   //when rectangle reach in the end of the screen return to beginning
    if(i>=5) i=-1;     //colors
} //end draw
/**********************************************************/
