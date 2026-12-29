/*
 * LED RGB do ESP32-S3
 * Dostoiewsky Carvalho | DostoLab Tecnologia LTDA | https://dostolab.com.br
 * Licença: veja o arquivo LICENSE
 */

// Funcionou com a placa ESP32S3 Dev Module

#include <Adafruit_NeoPixel.h>

// Vermelho  (255, 0, 0)                                                                                                                                                                                                                                                                                                                              
// Verde  (0, 255, 0) 
// Azul  (0, 0, 255) 
// Amarelo  (255, 255, 0) 
// Ciano  (0, 255, 255) 
// Magenta  (255, 0, 255) 
// white  (255, 255, 255)
// black (0, 0, 0) 

// delay
int tempo = 1000;

// Define pin number
#define LED_PIN 48

// Define number of pixels
#define NUM_PIXELS 1

// Create pixel object with correct parameters
Adafruit_NeoPixel pixels(NUM_PIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  pixels.begin();
}

void loop() {
  // Set the pixel to red
  pixels.setPixelColor(0, pixels.Color(255, 0, 0));
  pixels.show();
  delay(tempo);
  
  // Set the pixel to green
  pixels.setPixelColor(0, pixels.Color(0, 255, 0) );
  pixels.show();
  delay(tempo);
  
  // Set the pixel to blue
  pixels.setPixelColor(0, pixels.Color(0, 0, 255));
  pixels.show();
  delay(tempo);

   // Set the pixel to yellow
  pixels.setPixelColor(0, pixels.Color(255, 255, 0) );
  pixels.show();
  delay(tempo);

   // Set the pixel to ciano
  pixels.setPixelColor(0, pixels.Color(0, 255, 255) );
  pixels.show();
  delay(tempo);

   // Set the pixel to magenta
  pixels.setPixelColor(0, pixels.Color(255, 0, 255));
  pixels.show();
  delay(tempo);

   // Set the pixel to white
  pixels.setPixelColor(0, pixels.Color(255, 255, 255));
  pixels.show();
  delay(tempo);

  // Set the pixel to black
  pixels.setPixelColor(0, pixels.Color(0, 0, 0));
  pixels.show();
  delay(tempo);
}
