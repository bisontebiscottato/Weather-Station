#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <ArduinoJson.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "config.h"

// Oggetti globali
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Variabili globali
unsigned long lastUpdate = 0;
unsigned long lastUpdateTimestamp = 0; // Timestamp dell'ultimo aggiornamento
unsigned long startTime = 0; // Tempo di avvio per calcolare l'ora

// Struttura per i dati meteo
struct WeatherData {
  float temperature;
  String description;
  int humidity;
  float pressure;
  String icon;
  bool valid;
};

WeatherData currentWeather;

// Dichiarazioni forward
void updateWeatherData();
void updateDisplay();
String getFormattedDateTime(unsigned long timestamp);
void syncTime();
void drawAnimatedBar();

void setup() {
  Serial.begin(115200);
  
  // Configurazione pin I2C per ESP8266
  Wire.begin(SDA_PIN, SCL_PIN);
  
  // Inizializzazione display
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.println(F("Connessione WiFi..."));
  display.display();
  
  // Connessione WiFi con timeout
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connessione WiFi in corso");
  
  unsigned long startAttemptTime = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < WIFI_TIMEOUT) {
    delay(500);
    Serial.print(".");
  }
  
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("\nTimeout connessione WiFi!");
    display.clearDisplay();
    display.println("Errore WiFi!");
    display.println("Riavvio...");
    display.display();
    delay(3000);
    ESP.restart();
  }
  
  Serial.println("");
  Serial.println("WiFi connesso!");
  Serial.println("IP: " + WiFi.localIP().toString());
  
  // Sincronizzazione orario
  syncTime();
  
  // Primo aggiornamento dati
  updateWeatherData();
  
  display.clearDisplay();
  display.println(F("WiFi OK!"));
  display.println("IP: " + WiFi.localIP().toString());
  display.display();
  delay(2000);
}

void loop() {
  // Aggiorna dati ogni 5 minuti
  if (millis() - lastUpdate >= UPDATE_INTERVAL_MS) {
    updateWeatherData();
    lastUpdate = millis();
  }
  
  // Aggiorna display ogni secondo
  updateDisplay();
  delay(1000);
}

void syncTime() {
  // Configura il fuso orario per l'Italia (UTC+1)
  configTime(TIMEZONE_OFFSET, 0, "pool.ntp.org", "time.nist.gov");
  
  Serial.println("Sincronizzazione orario...");
  
  // Aspetta la sincronizzazione
  int retries = 0;
  while (time(nullptr) < 24 * 3600 && retries < 10) {
    Serial.print(".");
    delay(500);
    retries++;
  }
  
  if (time(nullptr) > 24 * 3600) {
    Serial.println("\nOrario sincronizzato!");
    startTime = millis() - (time(nullptr) * 1000);
  } else {
    Serial.println("\nErrore sincronizzazione orario!");
    startTime = millis();
  }
}

void updateWeatherData() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi non connesso!");
    return;
  }
  
  WiFiClient client;
  HTTPClient http;
  String url = String("http://api.openweathermap.org/data/2.5/weather?q=") + CITY_NAME + "," + COUNTRY_CODE + "&appid=" + OPENWEATHER_API_KEY + "&units=metric&lang=it";
  
  http.begin(client, url);
  http.setTimeout(HTTP_TIMEOUT);
  int httpCode = http.GET();
  
  if (httpCode > 0) {
    String payload = http.getString();
    Serial.println("Risposta API: " + payload);
    
    // Parsing JSON
    DynamicJsonDocument doc(1024);
    DeserializationError error = deserializeJson(doc, payload);
    
    if (!error) {
      currentWeather.temperature = doc["main"]["temp"];
      currentWeather.description = doc["weather"][0]["description"].as<String>();
      currentWeather.humidity = doc["main"]["humidity"];
      currentWeather.pressure = doc["main"]["pressure"];
      currentWeather.icon = doc["weather"][0]["icon"].as<String>();
      currentWeather.valid = true;
      
      // Salva il timestamp dell'ultimo aggiornamento
      lastUpdateTimestamp = time(nullptr);
      
      Serial.println("Temperatura: " + String(currentWeather.temperature) + "C");
      Serial.println("Descrizione: " + currentWeather.description);
      Serial.println("Umidità: " + String(currentWeather.humidity) + "%");
      Serial.println("Ultimo aggiornamento: " + getFormattedDateTime(lastUpdateTimestamp));
    } else {
      Serial.println("Errore parsing JSON");
      currentWeather.valid = false;
    }
  } else {
    Serial.println("Errore HTTP: " + String(httpCode));
    currentWeather.valid = false;
  }
  
  http.end();
}

String getFormattedDateTime(unsigned long timestamp) {
  if (timestamp == 0) {
    return "Non disponibile";
  }
  
  // Converti timestamp in data e ora
  time_t rawtime = timestamp;
  struct tm * timeinfo;
  timeinfo = localtime(&rawtime);
  
  char dateTimeStr[20];
  sprintf(dateTimeStr, "%02d/%02d/%04d %02d:%02d", 
          timeinfo->tm_mday, 
          timeinfo->tm_mon + 1, 
          timeinfo->tm_year + 1900,
          timeinfo->tm_hour, 
          timeinfo->tm_min);
  
  return String(dateTimeStr);
}

void drawAnimatedBar() {
  // Disegna una riga di pixel accesi nell'ultima riga (riga 31)
  int y = SCREEN_HEIGHT - 1; // Ultima riga del display
  
  // Calcola la posizione dell'animazione basata sul tempo trascorso dall'ultimo aggiornamento
  unsigned long timeSinceUpdate = millis() - lastUpdate;
  float progress = (float)timeSinceUpdate / UPDATE_INTERVAL_MS; // Progresso da 0.0 a 1.0
  
  // Calcola la posizione dei 3 pixel spenti
  // Iniziano a sinistra (0) e arrivano a destra (SCREEN_WIDTH) in 5 minuti
  int pixelPosition = (int)(progress * (SCREEN_WIDTH + 3));
  
  // Disegna tutti i pixel accesi
  for (int x = 0; x < SCREEN_WIDTH; x++) {
    // Crea 3 pixel spenti che si muovono da sinistra a destra
    if (x >= pixelPosition && x < pixelPosition + 3) {
      display.drawPixel(x, y, SSD1306_BLACK); // Pixel spento
    } else {
      display.drawPixel(x, y, SSD1306_WHITE); // Pixel acceso
    }
  }
}

void updateDisplay() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  
  // Prima riga: città
  display.setCursor(0, 0);
  display.println(CITY_NAME);
  
  // Seconda riga: ultimo aggiornamento (senza "Agg.")
  String updateStr = getFormattedDateTime(lastUpdateTimestamp);
  display.setCursor(0, 10);
  display.println(updateStr);
  
  // Terza riga: temperatura e descrizione meteo
  if (currentWeather.valid) {
    display.setCursor(0, 20);
    display.println(String(currentWeather.temperature, 1) + "C " + currentWeather.description);
  } else {
    display.setCursor(0, 20);
    display.println("Dati non disponibili");
  }
  
  // Disegna la barra animata nell'ultima riga
  drawAnimatedBar();
  
  display.display();
}