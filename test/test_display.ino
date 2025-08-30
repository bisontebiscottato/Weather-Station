/*
  Test Display OLED 0.91"
  Questo sketch testa il funzionamento del display OLED
  senza connessione WiFi o API
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

// Pin I2C per ESP8266
#define SDA_PIN 4    // GPIO4 per ESP8266
#define SCL_PIN 5    // GPIO5 per ESP8266

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(115200);
  Serial.println("Test Display OLED 0.91\"");
  
  // Configurazione pin I2C per ESP8266
  Wire.begin(SDA_PIN, SCL_PIN);
  
  // Inizializzazione display
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  
  Serial.println("Display OLED inizializzato con successo!");
  
  // Test base
  testBasicDisplay();
  delay(2000);
  
  // Test testo
  testText();
  delay(2000);
  
  // Test grafica
  testGraphics();
  delay(2000);
}

void loop() {
  // Test animazione
  testAnimation();
  delay(1000);
}

void testBasicDisplay() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.println(F("Test Display OK!"));
  display.display();
}

void testText() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  
  display.setCursor(0, 0);
  display.println("Riga 1: Test");
  display.setCursor(0, 10);
  display.println("Riga 2: Display");
  display.setCursor(0, 20);
  display.println("Riga 3: OLED");
  
  display.display();
}

void testGraphics() {
  display.clearDisplay();
  
  // Disegna un rettangolo
  display.drawRect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, SSD1306_WHITE);
  
  // Disegna una linea diagonale
  display.drawLine(0, 0, SCREEN_WIDTH-1, SCREEN_HEIGHT-1, SSD1306_WHITE);
  
  // Disegna un cerchio al centro
  display.drawCircle(SCREEN_WIDTH/2, SCREEN_HEIGHT/2, 8, SSD1306_WHITE);
  
  display.display();
}

void testAnimation() {
  static int x = 0;
  static int direction = 1;
  
  display.clearDisplay();
  
  // Palla che rimbalza
  display.fillCircle(x, SCREEN_HEIGHT/2, 3, SSD1306_WHITE);
  
  // Aggiorna posizione
  x += direction * 2;
  if (x >= SCREEN_WIDTH-3 || x <= 3) {
    direction *= -1;
  }
  
  display.display();
}
