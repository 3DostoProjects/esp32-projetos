/*
 * FreeRTOS nos dois núcleos
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

/* EXECUTAR UM PROGRAMA NO LOOP SIMULTANEAMENTE COM UMA 
 * OUTRA TAREFA RODANDO NO OUTRO NÚCLEO.
 * Setup e Loop: Core(1) com prioridade(1)
 * Criar tarefa:  xTaskCreatePinnedToCore
 * Identificar o núcleo:  xPortGetCoreID()
 * Terminar tarefa: vTaskDelete(NULL);
 */

/*Define a variável Nucleo, e coloca-se o valor correspondente ao núcleo que se quer usar na execução das tarefas. */
static int Nucleo = 0;

const int ledEsp = 2;      //led da placa GPIO2
const int ledVerd = 15;    //led verde GPIO15

 
void setup() 
{ 
  Serial.begin(112500);
  pinMode(ledEsp, OUTPUT);
  pinMode(ledVerd, OUTPUT);
  //delay(1000);
  /* Mostra em qual Nucleo está rodando o setup.  */
  Serial.print("Iniciando configuracao no nucleo ");
  Serial.println(Nucleo);
 
  xTaskCreatePinnedToCore
  (
    Tarefa,           /* Tarefa ou Função  */
    "Tarefa",         /* Nome da Tarefa ou Função  */
    10000,            /* Tamanho da Pilha  */
    NULL,             /* Parâmetro de Entrada  */
    1,                /* Prioridade da   */
    NULL,             /* Identificador da   */
    Nucleo            /* Variável que define o núcleo que será usado na */
  ); 
  Serial.println("Tarefa Criada...");
}
 
void loop() 
{ 
  /*Plota na tela o nucleo usado no laço*/
  Serial.print("Loop -- Nucleo: ");
  Serial.println(xPortGetCoreID());
  digitalWrite(ledEsp, HIGH);
  delay(1000);
  digitalWrite(ledEsp, LOW);
  delay(1000);
  /*Cria uma condição infinita. */  //mas a tarefa no outro nucleo continua normalmente
  while (touchRead(13)<40)   //touch no pino 13 
  {                          //led da placa pisca mais rápido
   digitalWrite(2, HIGH);
   delay(200);
   digitalWrite(2,  LOW);
   delay(200);
  }
}

/*Cria a Função da Tarefa que vai mostrar qual o núcleo está rodando a tarefa. */
void Tarefa( void *Parametro )
{   
  String Mensagem = "Tarefa -- Nucleo: ";
  Mensagem = Mensagem + xPortGetCoreID();
 
  while(true)
  {
    Serial.println(Mensagem);
    digitalWrite(ledVerd, HIGH);
    delay(1000);
    digitalWrite(ledVerd, LOW);
    delay(1000);
  } 
  vTaskDelete(NULL);
}
