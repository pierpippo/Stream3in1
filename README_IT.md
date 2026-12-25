# Stream3in1 — Controller BLE 3-in-1 per ESP32

![Stream3in1 Project](Cover_01.jpg)
![Stream3in1 Project](Cover_02.jpg)
![Stream3in1 Project](Cover_03.jpg)
![Stream3in1 Project](Cover_04.jpg)
![Stream3in1 Project](wiring_diagram.jpg)

[🇬🇧 Read the documentation in English](README.md)

**Stream3in1** è un macro-controller Bluetooth Low Energy (BLE) 3-in-1 basato su **ESP32-WROOM-32 (CH340C)**, ispirato ed espanso a partire dal progetto originale [Streamo](https://github.com/VikVentor/streamo_resources) di Ventoron. Aggiunge un pulsante fisico dedicato per ciclare in sequenza tra tre modalità operative utilizzando un unico encoder rotativo KY-040 e un display OLED SSD1306 da 0.96".

---

## ✨ Funzionalità e Controlli

L'indicatore della modalità attiva cambia posizione nella barra superiore del display OLED (**Sinistra**, **Centro**, **Destra**) per un riconoscimento visivo immediato senza dover leggere l'etichetta.

| Modalità (Posizione OLED) | Rotazione Oraria (CW) | Rotazione Antioraria (CCW) | Pressione Breve Encoder | Pressione Lunga Encoder (1.2s) |
| :--- | :--- | :--- | :--- | :--- |
| **`[APPS]`** *(In alto a Sinistra)* | App / Sito successivo | App / Sito precedente | Apre il **Sito Web** associato | Avvia l'**App locale** associata |
| **`[AUDIO]`** *(In alto al Centro)* | Aumenta Volume (`+`) | Diminuisce Volume (`-`) | Mute / Unmute Audio | Mute / Unmute Audio |
| **`[MEDIA]`** *(In alto a Destra)* | Avanti veloce (`Freccia Destra`) | Indietro veloce (`Freccia Sinistra`) | Play / Pausa Multimediale | Play / Pausa Multimediale |

* **Filtro Anti-Rimbalzo (Debounce):** Protezione software integrata per ignorare i micro-impulsi generati dai contatti meccanici durante la rotazione dell'encoder KY-040.
* **Mappatura Tastiera Italiana:** Include la funzione `printItalian()` per tradurre correttamente caratteri speciali (`:`, `/`, `\`, `-`, `_`, `?`, `=`, `&`) su Windows con layout tastiera ITA.
* **Plug & Play BLE:** Emula una tastiera multimediale Bluetooth nativa (`Stream3in1`), senza richiedere programmi o script in background sul PC.

---

## 🛠️ Componenti Necessari e Cablaggio (Pinout)

### Componenti Hardware
* **Scheda ESP32-WROOM-32** (`ESP-32S` / `ESP32-DevKitC-32`) con convertitore USB-Seriale CH340C.
* **Display OLED I2C 0.96"** (monocromatico, driver SSD1306, indirizzo I2C `0x3C`).
* **Encoder Rotativo KY-040** con pulsante integrato.
* **1x Pulsante Tattile Momentaneo** (normalmente aperto) per il cambio modalità.

### Tabella Collegamenti

| Componente | Pin Componente | Pin ESP32 (GPIO) | Note |
| :--- | :--- | :--- | :--- |
| **Display OLED SSD1306** | `VCC` / `GND` | `3.3V` / `GND` | Alimentazione a 3.3V |
| **Display OLED SSD1306** | `SDA` / `SCL` | `GPIO 21` / `GPIO 22` | Bus I2C standard |
| **Encoder KY-040** | `+` / `GND` | `3.3V` / `GND` | Alimentazione a 3.3V |
| **Encoder KY-040** | `CLK` / `DT` | `GPIO 32` / `GPIO 33` | Segnali quadratura rotazione |
| **Encoder KY-040** | `SW` | `GPIO 25` | Pulsante integrato (`INPUT_PULLUP`) |
| **Pulsante Cambio Modalità** | `Pin 1` / `Pin 2` | `GPIO 26` / `GND` | Pull-up interno attivo (nessuna resistenza esterna) |

---

## ⚙️ Configurazione Arduino IDE

### 1. Driver CH340C e Gestore Schede (Versione 2.0.11 Obbligatoria)
1. **Driver CH340C:** Collega l'ESP32 via USB-C. Se il PC non rileva la porta COM, installa i [driver ufficiali WCH CH341SER](http://www.wch-ic.com/downloads/CH341SER_EXE.html).
2. **URL Gestore Schede:** Apri **File > Impostazioni** e incolla questo indirizzo in *URL aggiuntive per il Gestore schede*:
   ```text
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
3. **Installa Core ESP32 `2.0.11`:** Vai su **Strumenti > Scheda > Gestore schede**, cerca `esp32` (autore *Espressif Systems*), **seleziona tassativamente la versione `2.0.11`** dal menu a tendina e clicca su **Installa**.
   > ⚠️ **Importante:** Le versioni `3.x` del pacchetto ESP32 introducono modifiche allo stack Bluetooth che causano errori di compilazione con `BleKeyboard`.

### 2. Parametri Menu "Strumenti"

| Parametro | Valore da Selezionare | Motivazione |
| :--- | :--- | :--- |
| **Scheda (Board)** | `ESP32 Dev Module` | Profilo standard per ESP32-WROOM-32 |
| **Upload Speed** | `921600` *(oppure `115200`)* | Ridurre a `115200` in caso di errori di sincronizzazione CH340C |
| **CPU Frequency** | `240MHz (WiFi/BT)` | Frequenza operativa standard |
| **Flash Frequency / Mode** | `80MHz` / `QIO` | Impostazione predefinita |
| **Flash Size** | `4MB (32Mb)` | Memoria flash standard del modulo WROOM-32 |
| **Partition Scheme** | `Huge APP (3MB No OTA/1MB SPIFFS)` | **Indispensabile:** lo stack BLE supera la partizione default |
| **Core Debug Level** | `None` | Impostazione predefinita |
| **PSRAM** | `Disabled` | Il modulo WROOM-32 standard non monta PSRAM esterna |
| **Porta (Port)** | `COMx` *(es. COM3)* | Porta seriale associata al chip CH340C |

### 3. Librerie Necessarie e Caricamento
1. **Adafruit SSD1306:** Installabile da **Strumenti > Gestisci librerie** (accetta l'installazione delle dipendenze come *Adafruit GFX*).
2. **ESP32-BLE-Keyboard:** Scarica l'archivio `.ZIP` da [T-vK/ESP32-BLE-Keyboard](https://github.com/T-vK/ESP32-BLE-Keyboard) e installalo tramite **Sketch > Include libreria > Aggiungi libreria da file .ZIP**.
3. **Caricamento:** Inserisci `stream3in1.ino` e `apps.h` in una cartella chiamata `stream3in1`, apri `stream3in1.ino` e clicca su **Carica** *(tieni premuto il tasto `BOOT` sulla scheda se la scritta `Connecting...` non avanza)*.

---

## 💻 Codice Sorgente (Layout Tastiera Italiano)

> 🇬🇧 *Using a standard US English keyboard layout? Check out [README.md](README.md) for the standard US HID firmware.*

### `stream3in1.ino`

```cpp
/* Stream3in1 - 3 Modalità (Badge Dinamici) + Sito/App Diretti + Fix ITA + Anti-Rimbalzo
 * Basato sul progetto originale Streamo di Ventoron
 */
#include <BleKeyboard.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "apps.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

BleKeyboard bleKeyboard("Stream3in1");

// Pin Encoder Rotativo
const int clkPin = 32;
const int dtPin  = 33;
const int swPin  = 25;

// Pin Pulsante Cambio Modalità
const int modePin = 26;

// Gestione Modalità: 0 = APPS, 1 = VOLUME, 2 = VIDEO
int currentMode = 0;
bool lastModeButtonState = HIGH;
unsigned long lastModeDebounceTime = 0;
const unsigned long debounceDelay = 200;

int currentIndex = 0;
int lastCLKState = HIGH;
unsigned long lastRotateTime = 0;

bool buttonPressed = false;
bool longPressTriggered = false;
unsigned long pressStartTime = 0;
const unsigned long minPressTime = 60;    // Ignora falsi contatti sotto i 60 ms
const unsigned long longPressTime = 1200; // 1.2 secondi per avviare l'app

// Funzione per inviare testo corretto su tastiera Italiana (Windows)
void printItalian(const char* text) {
  for (int i = 0; text[i] != '\0'; i++) {
    char c = text[i];
    switch (c) {
      case ':':
        bleKeyboard.press(KEY_LEFT_SHIFT);
        bleKeyboard.write('.');
        bleKeyboard.releaseAll();
        break;
      case '/':
        bleKeyboard.press(KEY_LEFT_SHIFT);
        bleKeyboard.write('7');
        bleKeyboard.releaseAll();
        break;
      case '\\':
        bleKeyboard.write('`');
        break;
      case '-':
        bleKeyboard.write('/');
        break;
      case '_':
        bleKeyboard.press(KEY_LEFT_SHIFT);
        bleKeyboard.write('/');
        bleKeyboard.releaseAll();
        break;
      case '?':
        bleKeyboard.press(KEY_LEFT_SHIFT);
        bleKeyboard.write('-');
        bleKeyboard.releaseAll();
        break;
      case '=':
        bleKeyboard.press(KEY_LEFT_SHIFT);
        bleKeyboard.write('0');
        bleKeyboard.releaseAll();
        break;
      case '&':
        bleKeyboard.press(KEY_LEFT_SHIFT);
        bleKeyboard.write('6');
        bleKeyboard.releaseAll();
        break;
      default:
        bleKeyboard.write(c);
        break;
    }
    delay(15);
  }
}

void updateDisplay(const char* mainText, const char* bottomBadge = "") {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  int16_t bx1, by1;
  uint16_t bw, bh;

  // Posizionamento dinamico dell'indicatore modalità nella barra superiore
  if (currentMode == 0) {
    // [APPS] a SINISTRA
    display.setCursor(2, 0);
    display.println("[APPS]");
  } else if (currentMode == 1) {
    // [AUDIO] al CENTRO
    display.getTextBounds("[AUDIO]", 0, 0, &bx1, &by1, &bw, &bh);
    display.setCursor((SCREEN_WIDTH - bw) / 2, 0);
    display.println("[AUDIO]");
  } else if (currentMode == 2) {
    // [MEDIA] a DESTRA
    display.getTextBounds("[MEDIA]", 0, 0, &bx1, &by1, &bw, &bh);
    display.setCursor(SCREEN_WIDTH - bw - 2, 0);
    display.println("[MEDIA]");
  }

  // Eventuale indicatore azione (WEB / APP) in basso a sinistra
  if (strlen(bottomBadge) > 0) {
    display.setTextSize(1);
    display.setCursor(2, SCREEN_HEIGHT - 8);
    display.println(bottomBadge);
  }

  String text(mainText);
  int spaceIndex = text.indexOf(' ');

  if (spaceIndex > 0) {
    String first = text.substring(0, spaceIndex);
    String second = text.substring(spaceIndex + 1);

    display.setTextSize(2);
    int16_t x1, y1;
    uint16_t w, h;

    display.getTextBounds(first.c_str(), 0, 0, &x1, &y1, &w, &h);
    display.setCursor((SCREEN_WIDTH - w) / 2, 16);
    display.println(first);

    display.getTextBounds(second.c_str(), 0, 0, &x1, &y1, &w, &h);
    display.setCursor((SCREEN_WIDTH - w) / 2, 40);
    display.println(second);
  } else {
    display.setTextSize(2);
    int16_t x1, y1;
    uint16_t w, h;
    display.getTextBounds(mainText, 0, 0, &x1, &y1, &w, &h);
    display.setCursor((SCREEN_WIDTH - w) / 2, (SCREEN_HEIGHT - h) / 2 + 4);
    display.println(mainText);
  }

  display.display();
}

void showCurrentModeScreen() {
  if (currentMode == 0) {
    updateDisplay(apps[currentIndex].name);
  } else if (currentMode == 1) {
    updateDisplay("VOLUME");
  } else if (currentMode == 2) {
    updateDisplay("VIDEO");
  }
}

void launchTarget(int idx, bool openApp) {
  if (!bleKeyboard.isConnected()) return;

  if (openApp) {
    updateDisplay("Avvio App...", "APP");
  } else {
    updateDisplay("Apro Sito...", "WEB");
  }

  bleKeyboard.press(KEY_LEFT_GUI);
  bleKeyboard.press('r');
  delay(100);
  bleKeyboard.releaseAll();
  delay(500);

  if (openApp && apps[idx].appCommand[0] != 0) {
    printItalian(apps[idx].appCommand);
  } else {
    printItalian(apps[idx].siteCommand);
  }

  delay(100);
  bleKeyboard.write(KEY_RETURN);
  delay(500);
  updateDisplay(apps[idx].name);
}

void setup() {
  Serial.begin(115200);

  bleKeyboard.end();
  delay(100);
  bleKeyboard.begin();
  delay(2000);

  Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) while (1);

  pinMode(clkPin, INPUT_PULLUP);
  pinMode(dtPin, INPUT_PULLUP);
  pinMode(swPin, INPUT_PULLUP);
  pinMode(modePin, INPUT_PULLUP);

  showCurrentModeScreen();
}

void loop() {
  if (!bleKeyboard.isConnected()) return;

  // 1. Pulsante cambio modalità (Pin 26)
  bool currentModeBtn = digitalRead(modePin);
  if (currentModeBtn == LOW && lastModeButtonState == HIGH && (millis() - lastModeDebounceTime) > debounceDelay) {
    lastModeDebounceTime = millis();
    currentMode = (currentMode + 1) % 3;
    showCurrentModeScreen();
  }
  lastModeButtonState = currentModeBtn;

  // 2. Rotazione encoder
  int clkState = digitalRead(clkPin);
  if (clkState != lastCLKState) {
    if (clkState == LOW) {
      lastRotateTime = millis();
      bool clockwise = (digitalRead(dtPin) != clkState);

      if (currentMode == 0) {
        if (clockwise) currentIndex++;
        else currentIndex--;

        if (currentIndex >= totalApps) currentIndex = 0;
        if (currentIndex < 0) currentIndex = totalApps - 1;
        updateDisplay(apps[currentIndex].name);

      } else if (currentMode == 1) {
        if (clockwise) {
          bleKeyboard.write(KEY_MEDIA_VOLUME_UP);
          updateDisplay("VOL +");
        } else {
          bleKeyboard.write(KEY_MEDIA_VOLUME_DOWN);
          updateDisplay("VOL -");
        }

      } else if (currentMode == 2) {
        if (clockwise) {
          bleKeyboard.write(KEY_RIGHT_ARROW);
          updateDisplay("AVANTI >>");
        } else {
          bleKeyboard.write(KEY_LEFT_ARROW);
          updateDisplay("<< INDIETRO");
        }
      }
    }
  }
  lastCLKState = clkState;

  // 3. Pressione encoder (Pin 25) - Ignora falsi impulsi subito dopo la rotazione
  if (millis() - lastRotateTime < 100) {
    buttonPressed = false;
    return;
  }

  bool swState = digitalRead(swPin) == LOW;

  if (swState && !buttonPressed) {
    buttonPressed = true;
    longPressTriggered = false;
    pressStartTime = millis();
  }

  // Trigger immediato pressione lunga in modalità APPS
  if (swState && buttonPressed && !longPressTriggered && currentMode == 0) {
    if ((millis() - pressStartTime) >= longPressTime) {
      longPressTriggered = true;
      launchTarget(currentIndex, true); // Pressione lunga -> Avvia APP
    }
  }

  // Rilascio del pulsante
  if (!swState && buttonPressed) {
    unsigned long pressDuration = millis() - pressStartTime;
    buttonPressed = false;

    if (pressDuration >= minPressTime) {
      if (currentMode == 0) {
        if (!longPressTriggered) {
          launchTarget(currentIndex, false); // Pressione breve -> Apre SITO WEB
        }
      } else if (currentMode == 1) {
        bleKeyboard.write(KEY_MEDIA_MUTE);
        updateDisplay("MUTE / UNMUTE");
      } else if (currentMode == 2) {
        bleKeyboard.write(KEY_MEDIA_PLAY_PAUSE);
        updateDisplay("PLAY / PAUSA");
      }
    }
  }
}
```

### `apps.h`

```cpp
#ifndef APPS_H
#define APPS_H

struct App {
  const char* name;
  const char* appCommand;   // Comando Win+R per applicazione locale
  const char* siteCommand;  // URL web alternativo
};

App apps[] = {
  {"Spotify", "spotify:", "https://open.spotify.com"},
  {"YouTube", "youtube:", "https://www.youtube.com"},
  {"ChatGPT", "https://chatgpt.com", "https://chatgpt.com"},
  {"Discord", "discord:", "https://discord.com"},
  {"Gmail", "https://mail.google.com", "https://mail.google.com"},
  {"Steam", "steam://", "steam://"},
  {"VSCode", "Code", "Code"},
  {"Maker World", "https://makerworld.com", "https://makerworld.com"},
  {"Bambu Studio", "\"C:\\Program Files\\Bambu Studio\\bambu-studio.exe\"", "https://bambulab.com"},
  {"Whatsapp", "whatsapp:", "https://web.whatsapp.com"}
};

int totalApps = sizeof(apps) / sizeof(App);

#endif
```

---

## 🙌 Crediti e Riconoscimenti
* Ispirato al concept e al codice base originale **Streamo** di [VikVentor / Ventoron](https://github.com/VikVentor/streamo_resources).
* Libreria Bluetooth HID: [T-vK/ESP32-BLE-Keyboard](https://github.com/T-vK/ESP32-BLE-Keyboard).
