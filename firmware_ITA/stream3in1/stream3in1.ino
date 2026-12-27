/* Stream3in1 (ITA) - Lettura Encoder ad Interrupt + Anti-Rimbalzo Avanzato + Fix Tastiera ITA */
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

// Variabili per lettura Encoder tramite Interrupt (Macchina a stati)
volatile int encoderTicks = 0;
volatile uint8_t oldAB = 3;
volatile unsigned long lastISRRotateTime = 0;
const int8_t encStates[] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};

// Gestione Modalità: 0 = APPS, 1 = VOLUME, 2 = VIDEO
int currentMode = 0;
bool lastModeButtonState = HIGH;
unsigned long lastModeDebounceTime = 0;
const unsigned long modeDebounceDelay = 200;

int currentIndex = 0;

// Gestione avanzata pulsante encoder (Doppio filtro anti-rimbalzo)
bool swStableState = HIGH;
bool swLastReading = HIGH;
unsigned long swLastDebounceTime = 0;
const unsigned long swDebounceDelay = 45;

bool buttonActive = false;
bool longPressTriggered = false;
unsigned long pressStartTime = 0;
const unsigned long longPressTime = 1200;

void IRAM_ATTR readEncoderISR() {
  oldAB <<= 2;
  if (digitalRead(clkPin)) oldAB |= 0x02;
  if (digitalRead(dtPin))  oldAB |= 0x01;

  int8_t step = encStates[(oldAB & 0x0f)];
  if (step != 0) {
    static int8_t subSteps = 0;
    subSteps += step;
    lastISRRotateTime = millis();

    if (subSteps >= 4) {
      encoderTicks++;
      subSteps = 0;
    } else if (subSteps <= -4) {
      encoderTicks--;
      subSteps = 0;
    }
  }
}

void printItalian(const char* text) {
  for (int i = 0; text[i] != '\0'; i++) {
    char c = text[i];
    switch (c) {
      case '"':
        bleKeyboard.press(KEY_LEFT_SHIFT);
        bleKeyboard.write('2');
        bleKeyboard.releaseAll();
        break;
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
    delay(20);
  }
}

void updateDisplay(const char* mainText, const char* bottomBadge = "") {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  int16_t bx1, by1;
  uint16_t bw, bh;

  if (currentMode == 0) {
    display.setCursor(2, 0);
    display.println("[APPS]");
  } else if (currentMode == 1) {
    display.getTextBounds("[AUDIO]", 0, 0, &bx1, &by1, &bw, &bh);
    display.setCursor((SCREEN_WIDTH - bw) / 2, 0);
    display.println("[AUDIO]");
  } else if (currentMode == 2) {
    display.getTextBounds("[MEDIA]", 0, 0, &bx1, &by1, &bw, &bh);
    display.setCursor(SCREEN_WIDTH - bw - 2, 0);
    display.println("[MEDIA]");
  }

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

  delay(150);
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
  Wire.setClock(400000);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) while (1);

  pinMode(clkPin, INPUT_PULLUP);
  pinMode(dtPin, INPUT_PULLUP);
  pinMode(swPin, INPUT_PULLUP);
  pinMode(modePin, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(clkPin), readEncoderISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(dtPin), readEncoderISR, CHANGE);

  showCurrentModeScreen();
}

void loop() {
  if (!bleKeyboard.isConnected()) return;

  bool currentModeBtn = digitalRead(modePin);
  if (currentModeBtn == LOW && lastModeButtonState == HIGH && (millis() - lastModeDebounceTime) > modeDebounceDelay) {
    lastModeDebounceTime = millis();
    currentMode = (currentMode + 1) % 3;
    showCurrentModeScreen();
  }
  lastModeButtonState = currentModeBtn;

  int ticks = 0;
  noInterrupts();
  if (encoderTicks != 0) {
    ticks = encoderTicks;
    encoderTicks = 0;
  }
  interrupts();

  if (ticks != 0) {
    buttonActive = false;

    int steps = abs(ticks);
    bool clockwise = (ticks > 0);

    for (int i = 0; i < steps; i++) {
      if (currentMode == 0) {
        if (clockwise) currentIndex++;
        else currentIndex--;

        if (currentIndex >= totalApps) currentIndex = 0;
        if (currentIndex < 0) currentIndex = totalApps - 1;

      } else if (currentMode == 1) {
        if (clockwise) bleKeyboard.write(KEY_MEDIA_VOLUME_UP);
        else bleKeyboard.write(KEY_MEDIA_VOLUME_DOWN);
        delay(10);

      } else if (currentMode == 2) {
        if (clockwise) bleKeyboard.write(KEY_RIGHT_ARROW);
        else bleKeyboard.write(KEY_LEFT_ARROW);
        delay(10);
      }
    }

    if (currentMode == 0) {
      updateDisplay(apps[currentIndex].name);
    } else if (currentMode == 1) {
      updateDisplay(clockwise ? "VOL +" : "VOL -");
    } else if (currentMode == 2) {
      updateDisplay(clockwise ? "AVANTI >>" : "<< INDIETRO");
    }
  }

  if (millis() - lastISRRotateTime < 150) {
    swStableState = HIGH;
    swLastReading = HIGH;
    buttonActive = false;
    return;
  }

  bool reading = digitalRead(swPin);
  if (reading != swLastReading) {
    swLastDebounceTime = millis();
  }
  swLastReading = reading;

  if ((millis() - swLastDebounceTime) > swDebounceDelay) {
    if (reading != swStableState) {
      swStableState = reading;

      if (swStableState == LOW) {
        buttonActive = true;
        longPressTriggered = false;
        pressStartTime = millis();
      } else if (swStableState == HIGH && buttonActive) {
        buttonActive = false;
        if (!longPressTriggered) {
          if (currentMode == 0) {
            launchTarget(currentIndex, false);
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
  }

  if (buttonActive && !longPressTriggered && currentMode == 0) {
    if ((millis() - pressStartTime) >= longPressTime) {
      longPressTriggered = true;
      launchTarget(currentIndex, true);
    }
  }
}
