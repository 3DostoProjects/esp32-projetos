/*
 * Painel touch 480x480 para 3 relés
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

#include "config.h"  // copie config.example.h para config.h
/*
Sistema de Controle Remoto com Display e Touch

Autor: Dostoiewsky 
Data: 23/04/2024

Este código implementa um sistema de controle remoto utilizando um display touchscreen.
Ele permite controlar até três dispositivos conectados aos relés, exibindo as horas, a data,
a temperatura da CPU e informações de rede. O usuário pode interagir tocando na tela para
acionar ou desligar os dispositivos conectados aos relés. Além disso, o código inclui
funcionalidades para sincronizar o tempo via WiFi e desenhar retas paralelas no display.

Obs: Delete as bibliotecas atualizadas Arduino_GFX_Library.h e TAMC_GT911.h. Instale as que estão 
na pasta do codigo. 
Não consegui fazer funcionar com a bibioteca Lgvl.
*/

// Inclui as bibliotecas necessárias

// Display e Touch
#include <Arduino_GFX_Library.h> 
#include <Touch_GT911.h>

// WiFi e NTP
#include <Arduino.h>
#include <WiFi.h>
#include <NTPClient.h>
#include <WiFiUdp.h>

// Definido os pinos dos reles
const int rele_1 = 1;
const int rele_2 = 2;
const int rele_3 = 40;

// Variáveis Globais para a função drawParallelLines()
int lineLength = 460; // Comprimento de cada linha
int lineSpacing = 20; // Espaço entre as linhas
int angle = 45; // Ângulo em graus
int startX = -100; // Posição inicial X
int startY = 120; // Posição inicial Y

// Delay na troca de telas
int tempo = 1000;

// Define o deslocamento UTC para o horário local
const long utcOffsetInSeconds = -10800;

// Cria um objeto UDP para o cliente NTP
WiFiUDP ntpUDP;

// Cria um cliente NTP
NTPClient timeClient(ntpUDP, "pool.ntp.org", utcOffsetInSeconds);

// Variáveis para controlar a atualização do tempo
unsigned long lastTimeUpdate = 0;
const unsigned long updateTimeInterval = 1000;

// Define o pino para o backlight do display
#define GFX_BL 38

// Define os pinos e parâmetros para o touchscreen
#define TOUCH_SCL 45
#define TOUCH_SDA 19
#define TOUCH_INT -1
#define TOUCH_RST -1
#define TOUCH_ROTATION ROTATION_NORMAL
#define TOUCH_MAP_X1 480
#define TOUCH_MAP_X2 0
#define TOUCH_MAP_Y1 480
#define TOUCH_MAP_Y2 0

// Variáveis para armazenar a última posição do toque
int touch_last_x = 0, touch_last_y = 0;

// Cria um objeto para o touchscreen
Touch_GT911 ts = Touch_GT911(TOUCH_SDA, TOUCH_SCL, TOUCH_INT, TOUCH_RST, max(TOUCH_MAP_X1, TOUCH_MAP_X2), max(TOUCH_MAP_Y1, TOUCH_MAP_Y2));

// Cria um objeto para o barramento do display
Arduino_ESP32RGBPanel *bus = new Arduino_ESP32RGBPanel(
  39, 48, 47, 18, 17, 16, 21, 11, 12, 13, 14, 0, 8, 20, 3, 46, 9, 10, 4, 5, 6, 7, 15
);

// Cria um objeto para o display
Arduino_ST7701_RGBPanel *gfx = new Arduino_ST7701_RGBPanel(
  bus, GFX_NOT_DEFINED, 0, true, 480, 480,
  st7701_type1_init_operations, sizeof(st7701_type1_init_operations), true,
  10, 8, 50, 10, 8, 20
);

// Protótipo das Funções
void touch_init();
bool touch_touched();
void toque_para_continuar();
void connectToWiFi();
void exibir_horas();
void tela_reles();
void drawParallelLines();
bool interrupcao(void *);

// ************************************************************************ //
// SETUP - Função de configuração inicial
void setup() {
    
  // Inicia a comunicação serial
  Serial.begin(115200);

  // Pinos dos relés
  pinMode(rele_1, OUTPUT);
  digitalWrite(rele_1, LOW);

  pinMode(rele_2, OUTPUT);
  digitalWrite(rele_2, LOW);

  pinMode(rele_3, OUTPUT);
  digitalWrite(rele_3, LOW);

  // Configura o pino do backlight como saída e o liga
  pinMode(GFX_BL, OUTPUT);
  digitalWrite(GFX_BL, HIGH);

  // Inicia o display e o touchscreen
  gfx->begin();
  gfx->fillScreen(BLACK);
  touch_init();

  // Conecta ao WiFi e inicia o cliente NTP
  connectToWiFi();
  timeClient.begin();

  // Mostra a conexão na tela
  delay(3000);

  // Armazena o momento da última atualização do tempo
  lastTimeUpdate = millis();
  
  // Configura o display
  gfx->fillScreen(BLACK);
  gfx->setTextColor(WHITE);
  gfx->setTextSize(3);
  gfx->setCursor((480/2)-90, 480/2); // Centralizando o texto na tela
  gfx->print("Hello World!");

  // Aguarda 3 segundos
  delay(3000);
} // end setup

// ************************************************************************ //
// LOOP - Função principal que é executada repetidamente
void loop() {

  // Chama a função toque para continuar
  toque_para_continuar();
 
} // end loop

// ************************************************************************ //
// Função para inicializar o touchscreen
void touch_init() {
  // Inicia a comunicação I2C
  Wire.begin(TOUCH_SDA, TOUCH_SCL);

  // Inicia o touchscreen
  ts.begin();

  // Configura a rotação do touchscreen
  ts.setRotation(TOUCH_ROTATION);
} // end touch_init

// ************************************************************************ //
// Função para verificar se o touchscreen foi tocado
bool touch_touched() {
  // Lê o estado do touchscreen
  ts.read();

  // Retorna se o touchscreen foi tocado
  return ts.isTouched;
} // end touch_init

// ************************************************************************ //
// Função para aguardar um toque para continuar
void toque_para_continuar() {
  // Configura o display
  gfx->fillScreen(BLACK);

  // Chama a função para desenhar as retas paralelas 45° na tela
  drawParallelLines(startX, startY, lineLength, lineSpacing, angle);

  gfx->drawRect(150, 190, 200, 130, BLACK); // para ter ideia da area touch
  gfx->setTextSize(4);
  gfx->setTextColor(WHITE);
  gfx->setCursor(150, 190);
  gfx->println("TOUCH");
  gfx->setCursor(150, 240);
  gfx->println("TO");
  gfx->setCursor(150, 290);
  gfx->println("CONTINUE...");
  
  // Aguarda um toque
  while (1) {  
    // Atualiza a hora a cada segundo
    if (millis() - lastTimeUpdate >= updateTimeInterval) {
      exibir_horas();
      lastTimeUpdate = millis();
    }  

    // Verifica se o touchscreen foi tocado
    if (touch_touched()) {
      // Lê a posição do toque
      ts.read();
      touch_last_x = map(ts.points[0].x, TOUCH_MAP_X1, TOUCH_MAP_X2, 0, 480 - 1);
      touch_last_y = map(ts.points[0].y, TOUCH_MAP_Y1, TOUCH_MAP_Y2, 0, 480 - 1);

      // Verifica se o toque foi dentro da área definida
      if (touch_last_x > 150 && touch_last_x < 300 && touch_last_y > 190 && touch_last_y < 330) {
        tela_reles(); // Se for tocado vai para a tela de relés
        break;
      }
    }
    delay(10);     
  } // while
} // end toque_para_continuar

// ************************************************************************ //
// Função para conectar ao WiFi
void connectToWiFi() {
  // Inicia a conexão ao WiFi
  Serial.print("Connecting to ");
  Serial.println("Your WiFi SSID");
  WiFi.begin(WIFI_SSID, WIFI_SENHA);
  gfx->setTextColor(YELLOW); //
  gfx->print("Conecting to WiFi "); // display

  // Aguarda a conexão ao WiFi
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    gfx->setTextColor(YELLOW); // 
    gfx->print("."); // display
  }

  // Exibe o status da conexão
  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
  gfx->print("\n"); //
  gfx->setTextColor(YELLOW); //
  gfx->print(WiFi.localIP()); // display
} // end connect_to_wifi

// ************************************************************************ //
// Função para exibir as horas
void exibir_horas() {
  // Atualiza o cliente NTP
  timeClient.update();

  // Formata a hora
  String formattedTime = timeClient.getFormattedTime();

  // Formata a data
  
  //Week Days
  String weekDays[7]={"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};

  //Month names
  String months[12]={"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
  
  // Exibi o numero de segundos desde 1/1/1970
  time_t epochTime = timeClient.getEpochTime();
  Serial.print("Epoch Time: ");
  Serial.println(epochTime);

  //Get a time structure
  struct tm *ptm = gmtime ((time_t *)&epochTime); 

  int monthDay = ptm->tm_mday;
  Serial.print("Month day: ");
  Serial.println(monthDay);

  int currentMonth = ptm->tm_mon+1;
  Serial.print("Month: ");
  Serial.println(currentMonth);

  String currentMonthName = months[currentMonth-1];
  Serial.print("Month name: ");
  Serial.println(currentMonthName);

  int currentYear = ptm->tm_year+1900;
  Serial.print("Year: ");
  Serial.println(currentYear);

  // Data completa:
  String currentDate = String(monthDay)  + "/" + String(currentMonth)  + "/" + String(currentYear);
  Serial.print("Current date: ");
  Serial.println(currentDate);

  // Configura o display para exibir a hora
  gfx->fillRect(15, 15, 150, 30, BLACK); // Atualiza apenas esse retângulo
  gfx->setTextColor(WHITE);
  gfx->setTextSize(3);
  gfx->setCursor(15, 15);
  gfx->print(formattedTime);

  // Configura o display para exibir a data
  gfx->fillRect(15, 50, 150, 30, BLACK); // Atualiza apenas esse retângulo
  gfx->setTextColor(WHITE);
  gfx->setTextSize(2);
  gfx->setCursor(15, 50); 
  gfx->print(currentDate);

  // Chama a função temperatura da CPU
  int temp = (float)temperatureRead();
  gfx->fillRoundRect(15, 75, 104, 30, 5, PURPLE);
  gfx->setTextColor(BLACK);
  gfx->setCursor(20, 83);
  String temperatura = "CPU:" + String(temp) + "*C";
  gfx->print(temperatura);
  

  // Configura o display para exibir o numero de segundos desde 1/1/1970
  // o IP e o SSID
  // Se você estiver usando o tempo epoch (em segundos), é necessário convertê-lo para uma string antes de concatená-lo com outras informações.
  String epochTimeString = String(epochTime);
  // Concatena todas as informações em uma única string
  String info = "Epoch Time: " + epochTimeString + ", IP: " + WiFi.localIP().toString() + ", SSID: " + WiFi.SSID(); 
  
  gfx->fillRect(15, 460, 465, 20, BLACK); // Atualiza apenas esse retângulo
  gfx->setTextSize(1);
  gfx->setTextColor(YELLOW);
  gfx->setCursor(15, 460); 
  gfx->print(info);
} // end exibir_horas

// ************************************************************************ //
// Variáveis Globais para tela_reles
bool rele_1_state = false;
bool rele_2_state = false;
bool rele_3_state = false;


void tela_reles() {
  // Tempo para mudar a tela sem acionar o touch indevidamente
  delay(150); // pode retirar se quiser e testar
  
  // Desenha os botoes dos reles
  gfx->fillScreen(BLACK);
  gfx->fillRoundRect(238, 145, 200, 50, 5, BLUE);
  gfx->setTextSize(2);
  gfx->setTextColor(WHITE);
  gfx->setCursor(285, 165);
  if (rele_1_state == false) {
    gfx->print("Rele_1 OFF");
  } else {gfx->print("Rele_1 ON");}
  
  gfx->fillRoundRect(238, 215, 200, 50, 5, BLUE);
  gfx->setTextSize(2);
  gfx->setTextColor(WHITE);
  gfx->setCursor(285, 235); 
  if (rele_2_state == false) {
    gfx->print("Rele_2 OFF");
  } else {gfx->print("Rele_2 ON");}

  gfx->fillRoundRect(238, 285, 200, 50, 5, BLUE);
  gfx->setTextSize(2);
  gfx->setTextColor(WHITE);
  gfx->setCursor(285, 305); 
  if (rele_3_state == false) {
    gfx->print("Rele_3 OFF");
  } else {gfx->print("Rele_3 ON");}

  //Desenha Home
  gfx->fillRoundRect(238, 355, 200, 50, 5, BLUE);
  gfx->setTextSize(2);
  gfx->setTextColor(WHITE);
  gfx->setCursor(300, 375);
  gfx->print("goHome"); 
  
  // Chama a função para desenhar as retas paralelas 45° na tela
  drawParallelLines(startX, startY, lineLength, lineSpacing, angle);;
 
// Aguarda um toque
  while (1) {  
    // Atualiza a hora a cada segundo
    if (millis() - lastTimeUpdate >= updateTimeInterval) {
      exibir_horas();
      lastTimeUpdate = millis();
    }  

    // Verifica se o touchscreen foi tocado
    if (touch_touched()) {
      // Lê a posição do toque
      ts.read();
      touch_last_x = map(ts.points[0].x, TOUCH_MAP_X1, TOUCH_MAP_X2, 0, 480 - 1);
      touch_last_y = map(ts.points[0].y, TOUCH_MAP_Y1, TOUCH_MAP_Y2, 0, 480 - 1);

      // Botao Home - Verifica se o toque foi dentro da área definida 
      if (touch_last_x > 238 && touch_last_x < 438 && touch_last_y > 355 && touch_last_y < 405) {
        toque_para_continuar();     
      }
      
      // Botao rele 1 - Verifica se o toque foi dentro da área definida
      if (touch_last_x > 308 && touch_last_x < 438 && touch_last_y > 145 && touch_last_y < 195) {
          switch (rele_1_state) {
          case false: gfx->fillScreen(BLACK); 
                      gfx->setCursor(140, 240); 
                      gfx->setTextSize(2); 
                      gfx->print("ACIONOU A CARGA 1"); 
                      digitalWrite(rele_1, HIGH);
                      gfx->fillRoundRect(238, 145, 200, 50, 5, BLUE);
                      gfx->setTextSize(2);
                      gfx->setTextColor(WHITE);
                      gfx->setCursor(285, 165); 
                      gfx->print("Rele_1 ON");
                      rele_1_state = true;
                      delay(2000);
                      break;
          
          case true:  gfx->fillScreen(BLACK); 
                      gfx->setCursor(140, 240); 
                      gfx->setTextSize(2); 
                      gfx->print("DESLIGOU A CARGA 1"); 
                      digitalWrite(rele_1, LOW);
                      gfx->fillRoundRect(238, 145, 200, 50, 5, BLUE);
                      gfx->setTextSize(2);
                      gfx->setTextColor(WHITE);
                      gfx->setCursor(285, 165); 
                      gfx->print("Rele_1 OFF");
                      rele_1_state = false;
                      delay(1000);
                      break;
          } // end switch 1
          break;
      } // if touch_last

      // Botao rele 2 - Verifica se o toque foi dentro da área definida
      if (touch_last_x > 308 && touch_last_x < 438 && touch_last_y > 215 && touch_last_y < 265) {
          switch (rele_2_state) {
          case false: gfx->fillScreen(BLACK); 
                      gfx->setCursor(140, 240); 
                      gfx->setTextSize(2); 
                      gfx->print("ACIONOU A CARGA 2"); 
                      digitalWrite(rele_2, HIGH);
                      gfx->fillRoundRect(238, 145, 200, 50, 5, BLUE);
                      gfx->setTextSize(2);
                      gfx->setTextColor(WHITE);
                      gfx->setCursor(285, 165); 
                      gfx->print("Rele_2 ON");
                      rele_2_state = true;
                      delay(2000);
                      break;
          
          case true:  gfx->fillScreen(BLACK); 
                      gfx->setCursor(140, 240); 
                      gfx->setTextSize(2); 
                      gfx->print("DESLIGOU A CARGA 2"); 
                      digitalWrite(rele_2, LOW);
                      gfx->fillRoundRect(238, 145, 200, 50, 5, BLUE);
                      gfx->setTextSize(2);
                      gfx->setTextColor(WHITE);
                      gfx->setCursor(285, 165); 
                      gfx->print("Rele_2 OFF");
                      rele_2_state = false;
                      delay(2000);
                      break;
          } // end switch 2
          break;
      } // if touch_last

      // Botao rele 3 - Verifica se o toque foi dentro da área definida
      if (touch_last_x > 308 && touch_last_x < 438 && touch_last_y > 285 && touch_last_y < 335) {
          switch (rele_3_state) {
          case false: gfx->fillScreen(BLACK); 
                      gfx->setCursor(140, 240); 
                      gfx->setTextSize(2); 
                      gfx->print("ACIONOU A CARGA 3"); 
                      digitalWrite(rele_3, HIGH);
                      gfx->fillRoundRect(238, 145, 200, 50, 5, BLUE);
                      gfx->setTextSize(2);
                      gfx->setTextColor(WHITE);
                      gfx->setCursor(285, 165); 
                      gfx->print("Rele_3 ON");
                      rele_3_state = true;
                      delay(2000);
                      break;
          
          case true:  gfx->fillScreen(BLACK); 
                      gfx->setCursor(140, 240); 
                      gfx->setTextSize(2); 
                      gfx->print("DESLIGOU A CARGA 3"); 
                      digitalWrite(rele_3, LOW);
                      gfx->fillRoundRect(238, 145, 200, 50, 5, BLUE);
                      gfx->setTextSize(2);
                      gfx->setTextColor(WHITE);
                      gfx->setCursor(285, 165); 
                      gfx->print("Rele_3 OFF");
                      rele_3_state = false;
                      delay(2000);
                      break;
          } // end switch 3
          break;
      } // if touch_last

    } // if touch_touched
    delay(10); 
       
  } // while
} // end tela_reles

// ************************************************************************ //
// Desenha retas paralelas em 45°
void drawParallelLines(int startX, int startY, int lineLength, int lineSpacing, int angle) {
  
  for (int i = 0; i < 30; i++) {
    int posX1 = startX + (lineSpacing * i);
    int posY1 = startY;
    int posX2 = posX1 + lineLength * cos(angle * PI / 180);
    int posY2 = posY1 + lineLength * sin(angle * PI / 180);
    
    gfx->drawLine(posX1, posY1, posX2, posY2, BLUE);
  }
} // end drawParallelLines

// ************************************************************************ //
