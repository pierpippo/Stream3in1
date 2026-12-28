# Stream3in1

> **[Read the English documentation (README.md)](README.md)**

**Stream3in1** è un controller Bluetooth Low Energy (BLE) 3-in-1 fai-da-te basato su **ESP32-WROOM-32 (CH340C)**, **display OLED I2C da 0.96" (SSD1306)**, **encoder rotativo KY-040** e un pulsante dedicato per il cambio modalità.

Non necessita di nessun software addizionale installato sul vostro PC. Si collega tramite Bluetooth e si inizia ad utilizzare.

*(Ispirato al progetto originale Streamo di Ventoron, potenziato con lettura encoder tramite interrupt hardware, filtro anti-rimbalzo avanzato, avvio diretto Sito/App, mappatura tastiera Italiana e modalità Audio/Media).*

---
## Project Gallery

| | |
| :---: | :---: |
| ![Cover 01](Cover_01.jpg) | ![Cover 02](Cover_02.jpg) |
| ![Cover 03](Cover_03.jpg) | ![Cover 04](Cover_04.jpg) |

## Schema dei Collegamenti (Cablaggio)

![Schema Collegamenti Stream3in1](images/wiring.png)

| Componente | Pin | Pin ESP32-WROOM-32 |
| :--- | :--- | :--- |
| **OLED SSD1306** | `VCC` / `+` | `3V3` (3.3V) |
| **OLED SSD1306** | `GND` | `GND` |
| **OLED SSD1306** | `SDA` | `GPIO 21` |
| **OLED SSD1306** | `SCL` | `GPIO 22` |
| **Encoder KY-040** | `+` | `3V3` (3.3V) |
| **Encoder KY-040** | `GND` | `GND` |
| **Encoder KY-040** | `CLK` | `GPIO 32` |
| **Encoder KY-040** | `DT` | `GPIO 33` |
| **Encoder KY-040** | `SW` | `GPIO 25` |
| **Pulsante Modalità** | `Pin 1` | `GPIO 26` |
| **Pulsante Modalità** | `Pin 2` | `GND` |

---

## Modalità Operative e Comandi

Premendo il **Pulsante Modalità (GPIO 26)** si scorrono in sequenza le tre modalità. L'indicatore nella barra superiore del display cambia posizione per essere riconosciuto a colpo d'occhio:

| Modalità | Posizione Indicatore | Rotazione Oraria | Rotazione Antioraria | Pressione Breve (Clic) | Pressione Lunga (1.2s) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **APPS** | `[APPS]` (In alto a sinistra) | App/Sito successivo | App/Sito precedente | Apre Sito Web (`siteCommand`) | Avvia App Locale (`appCommand`) |
| **AUDIO** | `[AUDIO]` (In alto al centro) | Alza Volume | Abbassa Volume | Muto / Riattiva Audio | — |
| **MEDIA** | `[MEDIA]` (In alto a destra) | Avanti (`Freccia Destra`) | Indietro (`Freccia Sinistra`) | Play / Pausa | — |

---

## Configurazione IDE di Arduino (ESP32-WROOM-32 CH340C)

1. **Core ESP32 (Fondamentale):** Installa esattamente la versione **`2.0.11`** del pacchetto schede `esp32` (di Espressif Systems) da *Strumenti > Scheda > Gestore schede* (le versioni 3.x causano errori di compilazione con `BleKeyboard`).
2. **Impostazioni Scheda (Menu *Strumenti*):**
   * **Scheda:** `ESP32 Dev Module`
   * **Flash Size:** `4MB (32Mb)`
   * **Partition Scheme:** `Huge APP (3MB No OTA/1MB SPIFFS)`
   * **Upload Speed:** `921600` (oppure `115200` in caso di errori)
3. **Librerie Necessarie:**
   * `Adafruit SSD1306` e `Adafruit GFX` (dal Gestore Librerie)
   * `ESP32-BLE-Keyboard` di T-vK (installazione da file `.ZIP`)
4. **Scelta del Firmware:**
   * Usa la cartella `firmware_ITA/stream3in1/` per tastiere con layout **Italiano** (converte automaticamente `"`, `:`, `/`, `\`, `-`, `_`, `?`, `=`, `&`).
   * Usa la cartella `firmware_ENG/stream3in1/` per tastiere con layout standard **Inglese US**.

---

File da stampare in 3d:
Disponibili su MakerWorld: https://makerworld.com/it/models/3940968-diy-esp32-deck-volume-media-app-web-launcher#profileId-4587041
## Licenza

Rilasciato sotto [Licenza MIT](LICENSE) — Copyright (c) 2026 Pierpippo.
