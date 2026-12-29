/*
 * Automação residencial com Nextion e Blynk
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

#include "config.h"  // copie config.example.h para config.h
// AS CREDENCIAIS DO BLYNK DEVEM FICAR AQUI, NA LINHA 1
// BLYNK_TEMPLATE_ID vem do arquivo config.h
#define BLYNK_TEMPLATE_NAME "esp32 automation"
#define BLYNK_AUTH_TOKEN BLYNK_TOKEN

// Comente essa linha se não for imprimir na saída serial
#define BLYNK_PRINT Serial

/*************************************************************
ESP32 AUTOMAÇÃO USANDO O BLYNK IOT
Acionado os Relés, Leitura DHT11, Entrada Digital I1, RTC
Display Nextion, Blynk IOT
3DostoProjects
*************************************************************/

// Bibliotecas para acessar o Wifi e Blynk
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// Biblioteca com os pinos da ESP32 Automação
#include "pins_ESP32Autom.h"

/*--------------------------------------------------------------------------------*/
/*--------------------- NEXTION -------------------------*/  
#include <Nextion.h>  

NexPage page0 = NexPage(0, 0, "page0");
NexPage page1 = NexPage(1, 0, "page1");

NexDSButton bt0 = NexDSButton(1, 7, "bt0");   
NexDSButton bt1 = NexDSButton(1, 8, "bt1");   
NexDSButton bt2 = NexDSButton(1, 9, "bt2");   
NexDSButton bt3 = NexDSButton(1, 10, "bt3");  

NexNumber nUmid = NexNumber(1, 16, "n4");  
NexNumber nTemp = NexNumber(1, 13, "n3");  

NexTouch *nex_listen_list[] = {
  &bt0,
  &bt1,
  &bt2,
  &bt3,
  NULL
};

char buffer[100] = { 0 };

/*--------------------------------------------------------------------------------*/
/*----------------------- DHT11 -------------------------*/
#include <DHT.h>
#define DHTTYPE DHT11  

DHT dht(pinoDHT, DHTTYPE);
float Temperature;
float Humidity;

/*--------------------------------------------------------------------------------*/
/*------------------------ RTC --------------------------*/
#include <Wire.h>
#include "RTClib.h"
RTC_DS1307 rtc;  

int Min, Hour;
NexNumber numberHour = NexNumber(0, 4, "n0");  
NexNumber numberMin = NexNumber(0, 5, "n1");   

/*--------------------------------------------------------------------------------*/
// Variáveis do Nextion
uint32_t dual_state0;
uint32_t dual_state1;
uint32_t dual_state2;
uint32_t dual_state3;

// Variáveis para o Debounce do Botão Físico
int estadoAnteriorI1 = HIGH;
int estadoValidadoI1 = HIGH;
unsigned long ultimoDebounce = 0;

// Credenciais Blynk / WiFi
char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = WIFI_SSID;
char pass[] = WIFI_SENHA;

BlynkTimer timer;

// Função chamada ao conectar no Blynk
BLYNK_CONNECTED() {
  // Sincronização inicial (opcional)
}

/*--------------------------------------------------------------------------------*/
// Da plataforma Blynk para a ESP32 (App controla a Placa)

BLYNK_WRITE(V0) { // Relé 1
  int value = param.asInt();      
  digitalWrite(K1, value);        
  Blynk.virtualWrite(V1, value);  
}

BLYNK_WRITE(V6) { // Relé 2
  int value = param.asInt();      
  digitalWrite(K2, value);        
}

BLYNK_WRITE(V8) { // Relé 3
  int value = param.asInt();      
  digitalWrite(K3, value);        
}

BLYNK_WRITE(V7) { // Relé 4
  int value = param.asInt();      
  digitalWrite(K4, value);        
}

// Liga/Desliga sequencialmente todos os relés de forma assíncrona
BLYNK_WRITE(V4) {
  int value = param.asInt();  
  
  digitalWrite(K1, value);    
  Blynk.virtualWrite(V0, value);  
  Blynk.virtualWrite(V1, value);  
  
  // Usa o timer para não bloquear o Blynk.run()
  timer.setTimeout(100L, [value]() {
    digitalWrite(K2, value);  
    Blynk.virtualWrite(V6, value);
  });
  
  timer.setTimeout(200L, [value]() {
    digitalWrite(K3, value);  
    Blynk.virtualWrite(V8, value);  
  });
  
  timer.setTimeout(300L, [value]() {
    digitalWrite(K4, value);  
    Blynk.virtualWrite(V7, value);  
  });
}

/*--------------------------------------------------------------------------------*/
// Da ESP32 para a plataforma Blynk e Nextion

void myTimerEvent() {
  Blynk.virtualWrite(V2, millis() / 1000); // Uptime
}

// Leitura unificada a cada 2s para evitar travamento do DHT11
void atualizaSensores() {
  Temperature = dht.readTemperature();  
  Humidity = dht.readHumidity();  

  // Só envia se a leitura for válida
  if (!isnan(Temperature) && !isnan(Humidity)) {
    Blynk.virtualWrite(V5, Temperature);
    Blynk.virtualWrite(V3, Humidity);
    nUmid.setValue(Humidity);
    nTemp.setValue(Temperature);
  } else {
    Serial.println("Falha ao ler o DHT11!");
  }
}

// Atualização do RTC unificada no timer
void atualizaRTC() {
  DateTime now = rtc.now();
  Min = now.minute();
  Hour = now.hour();
  numberHour.setValue(Hour);
  numberMin.setValue(Min);
}

/*--------------------------------------------------------------------------------*/
void rele(void *ptr);

/*--------------------------------------------------------------------------------*/
// SETUP
void setup() {
  Serial.begin(115200);
  
  // NEXTION 
  nexInit();
  dbSerial.begin(9600);  
  delay(500);

  bt0.attachPush(rele, &bt0);  
  bt1.attachPush(rele, &bt1);
  bt2.attachPush(rele, &bt2);
  bt3.attachPush(rele, &bt3);
  
  // RTC 
  Wire.begin();
  if (!rtc.begin()) {                                     
    Serial.println("DS1307 não encontrado");  
  }
  
  // --- SINCRONIZAÇÃO DO RELÓGIO ---
  // Descomente a linha abaixo para atualizar a hora com a do seu PC, faça o upload, 
  // e depois comente-a novamente e faça um novo upload.
  //rtc.adjust(DateTime(F(__DATE__), F(__TIME__))); 

  if (!rtc.isrunning()) {                
    Serial.println("DS1307 NÃO está rodando!");  
    // Opcional: rtc.adjust(DateTime(F(__DATE__), F(__TIME__))); 
  } else {
    Serial.println("DS1307 funcionando corretamente.");
  }
  delay(100);  

  // PINOS 
  pinMode(I1, INPUT_PULLUP); 
  pinMode(pinoDHT, INPUT);  
  dht.begin();              
  
  pinMode(K1, OUTPUT);
  pinMode(K2, OUTPUT);
  pinMode(K3, OUTPUT);
  pinMode(K4, OUTPUT);

  // INICIA BLYNK
  Blynk.begin(auth, ssid, pass);

  // TIMERS (Centralizando as tarefas temporizadas)
  timer.setInterval(1000L, myTimerEvent);    // Uptime a cada 1s
  timer.setInterval(2000L, atualizaSensores);// DHT11 a cada 2s
  timer.setInterval(1000L, atualizaRTC);     // RTC a cada 1s
} 

/*--------------------------------------------------------------------------------*/
// LOOP
void loop() {
  Blynk.run();
  timer.run();
  nexLoop(nex_listen_list);
  
  leituraBotaoFisico();
} 

/*--------------------------------------------------------------------------------*/
// Função para ler o Botão I1 com Debounce não-bloqueante
void leituraBotaoFisico() {
  int estadoAtual = digitalRead(I1);
  
  if (estadoAtual != estadoAnteriorI1) {
    ultimoDebounce = millis();
  }
  
  if ((millis() - ultimoDebounce) > 50) {
    if (estadoAtual != estadoValidadoI1) {
      estadoValidadoI1 = estadoAtual;
      
      if (estadoValidadoI1 == LOW) { 
        bool novoEstado = !digitalRead(K1); 
        
        digitalWrite(K1, novoEstado);
        Blynk.virtualWrite(V0, novoEstado); 
        Blynk.virtualWrite(V1, novoEstado); 
        
        timer.setTimeout(100L, [novoEstado]() {
          digitalWrite(K2, novoEstado);
          Blynk.virtualWrite(V6, novoEstado);
        });
        
        timer.setTimeout(200L, [novoEstado]() {
          digitalWrite(K3, novoEstado);
          Blynk.virtualWrite(V8, novoEstado);
        });
        
        timer.setTimeout(300L, [novoEstado]() {
          digitalWrite(K4, novoEstado);
          Blynk.virtualWrite(V7, novoEstado);
        });
      }
    }
  }
  estadoAnteriorI1 = estadoAtual;
}

/*--------------------------------------------------------------------------------*/
// Função para acionar os relés pelo Nextion e atualizar o Blynk App
void rele(void *ptr) {
  
  bt0.getValue(&dual_state0);
  if (dual_state0 > 0) {
    digitalWrite(K1, HIGH);
    Blynk.virtualWrite(V0, 1); 
    Blynk.virtualWrite(V1, 1); 
  } else {
    digitalWrite(K1, LOW);
    Blynk.virtualWrite(V0, 0);
    Blynk.virtualWrite(V1, 0); 
  }

  bt1.getValue(&dual_state1);
  if (dual_state1 > 0) {
    digitalWrite(K2, HIGH);
    Blynk.virtualWrite(V6, 1);
  } else {
    digitalWrite(K2, LOW);
    Blynk.virtualWrite(V6, 0);
  }

  bt2.getValue(&dual_state2);
  if (dual_state2 > 0) {
    digitalWrite(K3, HIGH);
    Blynk.virtualWrite(V8, 1);
  } else {
    digitalWrite(K3, LOW);
    Blynk.virtualWrite(V8, 0);
  }

  bt3.getValue(&dual_state3);
  if (dual_state3 > 0) {
    digitalWrite(K4, HIGH);
    Blynk.virtualWrite(V7, 1);
  } else {
    digitalWrite(K4, LOW);
    Blynk.virtualWrite(V7, 0);
  }
}
