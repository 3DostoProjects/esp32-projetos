/*
 * Automação residencial com Nextion e Blynk
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

/*************************************************************
ESP32 AUTOMAÇÃO LOCAL
Acionado os Relés, Leitura DHT11, Entrada Digital I1, RTC
Display Nextion
3DostoProjects
*************************************************************/
// Lembre-se de evitar a função delay()!
// Para fazer leituras analógicas no ESP32 usar os registradores ADC1
// porque os ADC2 também fazem conexão WiFi causando instabilidade

// Biblioteca com os pinos da ESP32 Automação
#include "pins_ESP32Autom.h"

/*--------------------------------------------------------------------------------*/
/*--------------------- NEXTION -------------------------*/  
// Biblioteca do Nextion
#include <Nextion.h>  

NexPage page0 = NexPage(0, 0, "page0");
NexPage page1 = NexPage(1, 0, "page1");

NexDSButton bt0 = NexDSButton(1, 7, "bt0");   //(id pagina, id bt, nome) 
NexDSButton bt1 = NexDSButton(1, 8, "bt1");   
NexDSButton bt2 = NexDSButton(1, 9, "bt2");   
NexDSButton bt3 = NexDSButton(1, 10, "bt3");  

NexNumber nUmid = NexNumber(1, 16, "n4");  // Numeros
NexNumber nTemp = NexNumber(1, 13, "n3");  // Numeros

//Lista dos objetos que podem enviar comandos ao microcontrolador 
NexTouch *nex_listen_list[] = {
  &bt0,
  &bt1,
  &bt2,
  &bt3,
  NULL
};

//Memoria para funcionamento da biblioteca Nextion
char buffer[100] = { 0 };

/*--------------------------------------------------------------------------------*/
// Biblioteca do sensor de umidade e temperatura
#include <DHT.h>
#define DHTTYPE DHT11  // DHT 11

// Inicializa o sensor DHT.
DHT dht(pinoDHT, DHTTYPE);
float Temperature;
float Humidity;

unsigned long int tempoAnt = 0;

/*--------------------------------------------------------------------------------*/
// Biblioteca para o RTC
#include <Wire.h>
#include "RTClib.h"
RTC_DS1307 rtc;  //OBJETO DO TIPO RTC_DS1307

int Min, Hour;

NexNumber numberHour = NexNumber(0, 4, "n0");  
NexNumber numberMin = NexNumber(0, 5, "n1");   

unsigned long int tempoAnt2 = 0;

/*--------------------------------------------------------------------------------*/
// Para o Nextion
uint32_t dual_state0;
uint32_t dual_state1;
uint32_t dual_state2;
uint32_t dual_state3;

/*--------------------------------------------------------------------------------*/
/*---- Protótipo das Funções ------*/
// Função para acionar os relés pelo Nextion
void rele(void *ptr);

/*--------------------------------------------------------------------------------*/
// SETUP
void setup() {

  Serial.begin(115200);
  
  /*--------------------------*/
  /*---- NEXTION ------*/
  nexInit();
  dbSerial.begin(9600);  // inicia debug serial envia informação para o display

  delay(500);

  // CONFIGURA A FUNÇÃO EXECUTADA QUANDO TOCAR O BOTÃO
  bt0.attachPush(rele, &bt0);  // passa o valor do bt0 para a função void rele(*ptr)
  bt1.attachPush(rele, &bt1);
  bt2.attachPush(rele, &bt2);
  bt3.attachPush(rele, &bt3);
  dbSerial.println("Fim do Setup");
  
  /*--------------------------*/
  /* RTC */
  Wire.begin();

  if (!rtc.begin()) {                                 
    Serial.println("DS1307 não encontrado");  
    while (1);  // Trava aqui se der erro no RTC
  }
  
  // ATENÇÃO: DESCOMENTE PARA AJUSTAR AS HORAS DO RTC.
  // Em seguida comente a linha e faça o upload novamente;
  //rtc.adjust(DateTime(F(__DATE__), F(__TIME__))); // Atualiza pelo PC

  if (!rtc.isrunning()) {               
    Serial.println("DS1307 rodando!");  
  }
  delay(100);  

  /*--------------------------*/
  pinMode(I1, INPUT);       // Push button na entrada digital I1
  pinMode(pinoDHT, INPUT);  // DHT11
  dht.begin();              // inicializa o DHT
  
  // Reles
  pinMode(K1, OUTPUT);
  pinMode(K2, OUTPUT);
  pinMode(K3, OUTPUT);
  pinMode(K4, OUTPUT);

}  // end setup

/*--------------------------------------------------------------------------------*/
// LOOP
void loop() {

  /*---- NEXTION ------*/
  // Fica ouvindo o display para receber comandos
  nexLoop(nex_listen_list);

  //Atualiza os números do display Nextion a cada 1s (Sensores)
  if (millis() - tempoAnt > 1000) {
    tempoAnt = millis();

    float umidade = dht.readHumidity();
    float temperatura = dht.readTemperature();

    //Atualiza os números do display
    nUmid.setValue(umidade);
    nTemp.setValue(temperatura);
  }

  //Atualiza os números do display Nextion a cada 1s (RTC)
  if (millis() - tempoAnt2 > 1000) {
    tempoAnt2 = millis();

    DateTime now = rtc.now();
    Min = now.minute();
    Hour = now.hour();

    numberHour.setValue(Hour);
    numberMin.setValue(Min);
  }

  /*--------------------------*/
  // Ao acionar o push button entrada digital I1 liga/desliga os relés
  if (digitalRead(I1) == 0) {
    digitalWrite(K1, !digitalRead(K1));
    delay(50);
    digitalWrite(K2, !digitalRead(K2));
    delay(50);
    digitalWrite(K3, !digitalRead(K3));
    delay(50);
    digitalWrite(K4, !digitalRead(K4));
    delay(50);
  }

}  // end loop

/*--------------------------*/
// Função para acionar os relés pelo display Nextion
void rele(void *ptr) {
  //Verifica o estado do botão no display e atualiza o Relé 1
  bt0.getValue(&dual_state0);
  if (dual_state0 > 0) {
    digitalWrite(K1, HIGH);
  } else {
    digitalWrite(K1, LOW);
  }

  // Relé 2
  bt1.getValue(&dual_state1);
  if (dual_state1 > 0) {
    digitalWrite(K2, HIGH);
  } else {
    digitalWrite(K2, LOW);
  }

  // Relé 3
  bt2.getValue(&dual_state2);
  if (dual_state2 > 0) {
    digitalWrite(K3, HIGH);
  } else {
    digitalWrite(K3, LOW);
  }

  // Relé 4
  bt3.getValue(&dual_state3);
  if (dual_state3 > 0) {
    digitalWrite(K4, HIGH);
  } else {
    digitalWrite(K4, LOW);
  }
}  // end void rele
