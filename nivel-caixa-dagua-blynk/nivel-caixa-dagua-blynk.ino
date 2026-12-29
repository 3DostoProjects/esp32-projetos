/*
 * Nível da caixa d'água no Blynk
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

#include "config.h"  // copie config.example.h para config.h
/*************************************************************
  PROJETO: ULTRASSONIC METER COM ESP32 DEVKIT V1 E HC sr-04
  OBJETIVO: USANDO O BLYNK e um SENSOR ULTRASSÔNICO
  MEDIR uma DISTÂNCIA, ou o VOLUME DE UM RESERVATÓRIO, etc.
  AUTOR: Dostoiewsky Carvalho
  DATA: Agosto/2021

  Nota: Este projeto está configirado para medir uma caixa
  d'água de 500L usando a função map. 
  Altura do sensor = 720mm.
  Altura máxima da água = 580mm.
  Distância entre o sensor e a água = 140mm.
*************************************************************/
/* Comment this out to disable prints and save space */
#define BLYNK_PRINT Serial

/* Fill-in your Template ID (only if using Blynk.Cloud) */
//#define BLYNK_TEMPLATE_ID   "SEU_TEMPLATE_ID"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
//----------------------------------------
#define trigPin 2  //D2 - PINO DE TRIGGER PARA SENSOR ULTRASSONICO
#define echoPin 4  //D4 - PINO DE ECHO PARA SENSOR ULTRASSONICO

// --- Variáveis Globais ---
long duracao = 0;
float distancia = 0;
int volumevar = 0;

// Define um timer para usar um pino virtual do Blynk
BlynkTimer timerSensor_1;

// Função timer para ler o sensor através de um pino virtual
void lerSensor_1()
{
  int valorSensor1 = volumevar;   // valor medido pelo s.ultrassonico
  Blynk.virtualWrite(V1, valorSensor1);  //V1 pino virtual selecionado
}
//-----------------------------------------
// Token do Blynk
char auth[] = BLYNK_TOKEN;

// Nome e senha do wifi
char ssid[] = WIFI_SSID;
char pass[] = WIFI_SENHA;

//-----------------------------------------------------------
// Void Setup
 void setup()
{
  // Debug console
  Serial.begin(9600);
//-----------------------------------------------
  Serial.println(F("Monitorar Volume Caixa D'água - Adafruit MQTT"));
  // Conecta ao ponto de acesso WiFi
  Serial.println(); Serial.println();
  Serial.print("Conectando ao ");
  
  Serial.println("IP endereço: "); Serial.println(WiFi.localIP());

  pinMode(trigPin, OUTPUT); // saída para TRIGGER
  pinMode(echoPin, INPUT);  // entrada para ECHO
//------------------------------------------------
  Blynk.begin(auth, ssid, pass);

  // Pode alterar o tempo (tempo mínimo 100ms)
  timerSensor_1.setInterval(300L, lerSensor_1);
  
} //end setup

//-----------------------------------------------------------
// Void Loop  
void loop()
{
Blynk.run();
timerSensor_1.run();     // inicializa o BlynkTimer


  digitalWrite(trigPin, LOW);    // Limpa trigPin
  delayMicroseconds(2);          // aguarda 2 microsegundos
 
  digitalWrite(trigPin, HIGH);   // Seta trigPin HIGH aguarda 
  delayMicroseconds(10);         // aguada 10 microsegundos
  digitalWrite(trigPin, LOW);    // Seta trigPin LOW 
   
  // Leitura do echoPin, retorna a onda de som em microsegundos
  duracao = pulseIn(echoPin, HIGH);
  distancia= duracao*0.034/2;
  distancia = distancia*10; // converter cm para mm
 
  if (distancia > 720){  // leitura mínima. Reservatório vazio
      distancia = 720;
   }
  if (distancia < 140){  // leitura máxima. Reservatório cheio.
     distancia = 140;
   }
  volumevar = map(distancia, 140, 720, 500, 0); 
  /* Remapeia o range de leitura
   * Ao invés de ler de 37 a 96, lerá de 1000 a 0*/
 
  Serial.print("distancia:"); // imprime "distancia:"
  Serial.println(distancia);  // imprime a variavel distancia
  Serial.print("volume:");    // imprime "volume:"
  Serial.println(volumevar);  // imprime a variavel volume
   
  delay(1000);
  
     
} //end loop

//-----------------------------------------------------------
