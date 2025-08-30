// File di esempio per la configurazione
// Copia questo file come "config.h" e personalizza i parametri

#ifndef CONFIG_H
#define CONFIG_H

// Configurazione WiFi
#define WIFI_SSID "TUA_RETE_WIFI"           // Sostituisci con il nome della tua rete WiFi
#define WIFI_PASSWORD "TUA_PASSWORD_WIFI"   // Sostituisci con la password della tua rete WiFi

// Configurazione API OpenWeatherMap
#define OPENWEATHER_API_KEY "TUA_API_KEY_OPENWEATHERMAP"  // Sostituisci con la tua API key
#define CITY_NAME "Roma"                     // Sostituisci con la tua città
#define COUNTRY_CODE "IT"                    // Sostituisci con il codice del tuo paese

// Configurazione display OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

// Configurazione aggiornamento dati
#define UPDATE_INTERVAL_MINUTES 15          // Aggiorna ogni 15 minuti
#define UPDATE_INTERVAL_MS (UPDATE_INTERVAL_MINUTES * 60 * 1000)

// Configurazione fuso orario (UTC offset in secondi)
#define TIMEZONE_OFFSET 3600                // UTC+1 per Italia (3600 secondi)
// Per altri fusi orari:
// UTC+0: 0
// UTC+1: 3600 (Italia, Germania, Francia)
// UTC+2: 7200 (Grecia, Bulgaria)
// UTC-5: -18000 (Eastern Time USA)
// UTC-8: -28800 (Pacific Time USA)

#endif

