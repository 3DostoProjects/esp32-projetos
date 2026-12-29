/*
 * FreeRTOS nos dois núcleos
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

/* EXECUTAR UMA TAREFA NO NúCLEO (0) SIMULTANEAMENTE COM
 * OUTRAS DUAS TAREFAS NO NÚCLEO (1).
 * Todas com prioridade(1)  >> tentei usar prioridades diferentes mas não funcionou
 * Criar tarefa:  xTaskCreatePinnedToCore 
 * Identificar o núcleo:  xPortGetCoreID()
 * Terminar tarefa: vTaskDelete(NULL);
 */

/*Define a variável Nucleo, e coloca-se o valor correspondente ao núcleo que se quer usar na execução das tarefas. */
static int Nucleo_0 = 0;
static int Nucleo_1 = 1;

const int ledEsp = 2;      //led azul da placa GPIO2
const int ledVerd = 15;    //led verde GPIO15

//-------------------------------------------------------------------- 
void setup() 
{ 
  Serial.begin(112500);
  pinMode(ledEsp, OUTPUT);
  pinMode(ledVerd, OUTPUT);
    
  xTaskCreatePinnedToCore   //Led verde pisca a cada 1s - núcleo(0)
  (
    Tarefa1,           /* Tarefa ou Função  */
    "Tarefa1",         /* Nome da Tarefa ou Função  */
    10000,            /* Tamanho da Pilha  */
    NULL,             /* Parâmetro de Entrada  */
    1,                /* Prioridade da   */
    NULL,             /* Identificador da   */
    Nucleo_0            /* Variável que define o núcleo que será usado na */
  ); 
  
  Serial.println("Tarefa 1 criada...");

  xTaskCreatePinnedToCore      //Led da placa pisca a cada 1s - núcleo(1)
  (
    Tarefa2,
    "Tarefa2",
    10000,
    NULL,
    1,
    NULL,
    Nucleo_1
  );
  
  Serial.println("Tarefa 2 criada...");
  
  xTaskCreatePinnedToCore      //Ao pressionar o touch o led da placa pisca imediatamente a 200ms - núcleo (1)
  (
    Tarefa3,
    "Tarefa3",
    10000,
    NULL,
    1,
    NULL,
    Nucleo_1
   );
  
   Serial.println("Tarefa 3 criada...");

     
} //end setup 

//--------------------------------------------------------------------
void loop() 
{ 
    
}  //end loop
//--------------------------------------------------------------------
/*Cria a Função da Tarefa que vai mostrar qual o núcleo está rodando a tarefa. */
void Tarefa1( void *Parametro )
{   
  String Mensagem = "Tarefa -- Nucleo: ";
  Mensagem = Mensagem + xPortGetCoreID();    //concatenação das strings
  
  while(true)
  {
    Serial.println(Mensagem);
    digitalWrite(ledVerd, HIGH);
    delay(1000);
    digitalWrite(ledVerd, LOW);
    delay(1000);
  } 
  //vTaskDelete(NULL);
} 
//--------------------------------------------------------------------
void Tarefa2(void *Parametro)
{
  while(true)  //laço infinito
  {
    /*Plota na tela o nucleo usado no laço*/
    Serial.print("Loop -- Nucleo: ");
    Serial.println(xPortGetCoreID());
    digitalWrite(ledEsp, HIGH);
    delay(1000);
    digitalWrite(ledEsp, LOW);
    delay(1000);
  }
  //vTaskDelete(NULL);
}
//--------------------------------------------------------------------
void Tarefa3(void *Parametro)
{
  /*Cria uma condição infinita. */  
  while (true)   //ao tocar o touch no pino 13 
  {
    if(touchRead(13)<40) 
    {                        //led da placa pisca mais rápido
       digitalWrite(2, HIGH);
       delay(200);
       digitalWrite(2,  LOW);
       delay(200);
    }
  }
  //vTaskDelete(NULL);
}
//--------------------------------------------------------------------
