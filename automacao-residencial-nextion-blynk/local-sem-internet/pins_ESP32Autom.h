/*
 * Automação residencial com Nextion e Blynk
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

//ENTRADAS DIGITAIS I1 A I4 (5~25V)
//No ESP32, basta configurar os pinos da tabela a seguir como
//entrada (INPUT) sem pull-up e nem pull-down
#define I1 35
#define I2 34
#define I3 39
#define I4 36

//Saída de alimentação auxiliar 5V (100mA a 1,5A)

//Conector para módulo SD card
#define MISO 19
#define MOSI 23
#define CLK 18
#define CS 5

//Buzzer
#define Buzzer 4

//Interface de expansão de I/Os
//Ver o codigo exemplo Expansão_Relés na pasta ESP32Automacao

//Interface expansão I²C - RTC DS3231
#define SCL 22
#define SDA 21

//Saídas digitais a Relé
#define K1  13
#define K2  12
#define K3  27
#define K4  26

//Interfaces de displays e sensores
//Interface de displays I²C - LCD
#define SCL 22
#define SDA 21

/*
A conexão do display Nextion
deve ser feita entre pinos de
mesmo nome, não devem ser
invertidos RX e TX.
Os pinos TX e RX são conectados ao ESP32 respectivamente nos
IOs D16 (RX2) e D17 (TX2).
*/

//Interface sensores de temperatura - DHT11,
//DHT22 ou DS18B20
/*
No pino DT deve ser conectado o pino de dados do
sensor.
*/
#define pinoDHT 14

//Interface receptor IR VS1838B
/*
O pino 1 (pino de dados) está conectado ao IO D15 do ESP32. O
pino 3 (vcc) possui uma tensão de 3,3V.
*/
#define IR 15
