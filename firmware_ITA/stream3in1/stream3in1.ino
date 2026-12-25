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