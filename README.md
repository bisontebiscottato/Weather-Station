# Stazione Meteo ESP8266 con Display OLED

Una stazione meteo completa che utilizza ESP8266 per connettersi al WiFi, leggere i dati meteo da OpenWeatherMap e visualizzarli su un display OLED 0.91".

## Caratteristiche

- **Display OLED 0.91"** (128x32 pixel) per visualizzazione chiara
- **Connessione WiFi** per accesso a internet
- **API OpenWeatherMap** per dati meteo in tempo reale
- **Aggiornamento automatico** ogni 15 minuti
- **Sincronizzazione orario** tramite NTP
- **Visualizzazione** di città, ora, temperatura e condizioni meteo

## Hardware Richiesto

- **ESP8266 DevKit** (ESP-12E) o compatibile
- **Display OLED 0.91"** (128x32) con chip SSD1306
- **Cavi di collegamento** (Jumper wires)
- **Alimentazione USB** o esterna

## Collegamenti Hardware

| ESP8266 | Display OLED |
|---------|--------------|
| 3.3V    | VCC          |
| GND      | GND          |
| GPIO4    | SDA          |
| GPIO5    | SCL          |

## Configurazione

### 1. Installazione Dependencies

Il progetto utilizza PlatformIO e le seguenti librerie:
- `Adafruit SSD1306` - Driver display OLED
- `Adafruit GFX Library` - Libreria grafica
- `ArduinoJson` - Parsing JSON
- `WiFi` - Connessione WiFi (inclusa)
- `HTTPClient` - Client HTTP (incluso)
- `NTPClient` - Sincronizzazione orario

### 2. Configurazione WiFi e API

Modifica il file `include/config.h` con i tuoi parametri:

```cpp
// Configurazione WiFi
#define WIFI_SSID "TUA_RETE_WIFI"
#define WIFI_PASSWORD "TUA_PASSWORD_WIFI"

// Configurazione API OpenWeatherMap
#define OPENWEATHER_API_KEY "TUA_API_KEY_OPENWEATHERMAP"
#define CITY_NAME "Roma"
#define COUNTRY_CODE "IT"
```

### 3. Ottenere API Key OpenWeatherMap

1. Vai su [OpenWeatherMap](https://openweathermap.org/)
2. Crea un account gratuito
3. Genera una API key
4. Inserisci la key nel file `config.h`

### 4. Personalizzazione Città

Cambia `CITY_NAME` e `COUNTRY_CODE` nel file `config.h`:
- `CITY_NAME`: Nome della tua città
- `COUNTRY_CODE`: Codice paese ISO (es. "IT" per Italia, "US" per USA)

## Compilazione e Upload

1. Apri il progetto in PlatformIO
2. Assicurati che la board sia selezionata come `esp12e`
3. Clicca su "Build" per compilare
4. Clicca su "Upload" per caricare il codice

## Funzionamento

1. **Avvio**: Il dispositivo si connette al WiFi e mostra lo stato
2. **Primo aggiornamento**: Recupera immediatamente i dati meteo
3. **Aggiornamenti automatici**: Ogni 15 minuti aggiorna i dati
4. **Display**: Mostra continuamente città, ora e condizioni meteo

## Display OLED

Il display mostra 3 righe di informazioni:
- **Riga 1**: Nome della città
- **Riga 2**: Ora corrente (formato HH:MM:SS)
- **Riga 3**: Temperatura e descrizione condizioni meteo

## Risoluzione Problemi

### Display non funziona
- Verifica i collegamenti SDA/SCL
- Controlla che l'indirizzo I2C sia corretto (0x3C)
- Assicurati che l'alimentazione sia 3.3V

### WiFi non si connette
- Verifica SSID e password
- Controlla che la rete sia 2.4GHz (ESP8266 non supporta 5GHz)
- Assicurati che la rete sia accessibile

### API non risponde
- Verifica la validità dell'API key
- Controlla la connessione internet
- Verifica che la città sia corretta

## Personalizzazioni

### Cambiare intervallo aggiornamento
Modifica `UPDATE_INTERVAL_MINUTES` in `config.h`

### Aggiungere più dati meteo
Modifica la struttura `WeatherData` e la funzione `updateDisplay()`

### Cambiare fuso orario
Modifica `TIMEZONE_OFFSET` in `config.h` (in secondi)

## Licenza

Questo progetto è rilasciato sotto licenza MIT.

## Supporto

Per problemi o domande, controlla:
1. I messaggi di debug sulla Serial Monitor
2. La connessione WiFi
3. La validità dell'API key
4. I collegamenti hardware
