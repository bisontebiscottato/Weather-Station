#ifndef CONFIG_H
#define CONFIG_H

// Configurazione WiFi
#define WIFI_SSID "TP-Link_D7EA"
#define WIFI_PASSWORD "77210395"

// Configurazione API OpenWeatherMap
#define OPENWEATHER_API_KEY "3bd662e088d383e56b6af39c53025373"
#define CITY_NAME "Arezzo"
#define COUNTRY_CODE "IT"

// Configurazione display OLED per ESP8266
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

// Pin I2C per ESP8266
#define SDA_PIN 4    // GPIO4 per ESP8266
#define SCL_PIN 5    // GPIO5 per ESP8266

// Configurazione aggiornamento dati
#define UPDATE_INTERVAL_MINUTES 5
#define UPDATE_INTERVAL_MS (UPDATE_INTERVAL_MINUTES * 60 * 1000)

// Configurazione fuso orario (UTC offset in secondi)
#define TIMEZONE_OFFSET 3600  // UTC+1 per Italia

// Configurazioni specifiche ESP8266
#define WIFI_TIMEOUT 20000    // Timeout connessione WiFi in ms
#define HTTP_TIMEOUT 10000    // Timeout richieste HTTP in ms

#endif
