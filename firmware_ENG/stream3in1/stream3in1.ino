/* Stream3in1 - 3 Modes (Dynamic Badges) + Direct Web/App Launch + US Layout + Debounce
 * Based on the original Streamo project by Ventoron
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

// Rotary Encoder Pins
const int clkPin = 32;
const int dtPin  = 33;
const int swPin  = 25;

// Mode Switch Button Pin
const int modePin = 26;

// Mode Management: 0 = APPS, 1 = VOLUME, 2 = VIDEO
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
const unsigned long minPressTime = 60;    // Ignore glitches under 60 ms during rotation
const unsigned long longPressTime = 1200; // 1.2 seconds hold to launch local App

// Send characters with slight pacing for standard US English keyboard layout
void printStandardUS(const char* text) {
  for (int i = 0; text[i] != '\0'; i++) {
    bleKeyboard.write(text[i]);
    delay(15);
  }
}

void updateDisplay(const char* mainText, const char* bottomBadge = "") {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  int16_t bx1, by1;
  uint16_t bw, bh;

  // Dynamic positioning of the active mode indicator on the top bar
  if (currentMode == 0) {
    // [APPS] on the LEFT
    display.setCursor(2, 0);
    display.println("[APPS]");
  } else if (currentMode == 1) {
    // [AUDIO] in the CENTER
    display.getTextBounds("[AUDIO]", 0, 0, &bx1, &by1, &bw, &bh);
    display.setCursor((SCREEN_WIDTH - bw) / 2, 0);
    display.println("[AUDIO]");
  } else if (currentMode == 2) {
    // [MEDIA] on the RIGHT
    display.getTextBounds("[MEDIA]", 0, 0, &bx1, &by1, &bw, &bh);
    display.setCursor(SCREEN_WIDTH - bw - 2, 0);
    display.println("[MEDIA]");
  }

  // Optional action indicator (WEB / APP) at bottom-left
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
    updateDisplay("Launching...", "APP");
  } else {
    updateDisplay("Opening...", "WEB");
  }

  bleKeyboard.press(KEY_LEFT_GUI);
  bleKeyboard.press('r');
  delay(100);
  bleKeyboard.releaseAll();
  delay(500);

  if (openApp && apps[idx].appCommand[0] != 0) {
    printStandardUS(apps[idx].appCommand);
  } else {
    printStandardUS(apps[idx].siteCommand);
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

  // 1. Mode switch button (Pin 26)
  bool currentModeBtn = digitalRead(modePin);
  if (currentModeBtn == LOW && lastModeButtonState == HIGH && (millis() - lastModeDebounceTime) > debounceDelay) {
    lastModeDebounceTime = millis();
    currentMode = (currentMode + 1) % 3;
    showCurrentModeScreen();
  }
  lastModeButtonState = currentModeBtn;

  // 2. Rotary encoder rotation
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
          updateDisplay("FORWARD >>");
        } else {
          bleKeyboard.write(KEY_LEFT_ARROW);
          updateDisplay("<< BACK");
        }
      }
    }
  }
  lastCLKState = clkState;

  // 3. Encoder push switch (Pin 25) - Ignore bounce immediately after rotation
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

  // Immediate trigger on long press in APPS mode
  if (swState && buttonPressed && !longPressTriggered && currentMode == 0) {
    if ((millis() - pressStartTime) >= longPressTime) {
      longPressTriggered = true;
      launchTarget(currentIndex, true); // Long press -> Launch local APP
    }
  }

  // Button release
  if (!swState && buttonPressed) {
    unsigned long pressDuration = millis() - pressStartTime;
    buttonPressed = false;

    if (pressDuration >= minPressTime) {
      if (currentMode == 0) {
        if (!longPressTriggered) {
          launchTarget(currentIndex, false); // Short press -> Open WEBSITE
        }
      } else if (currentMode == 1) {
        bleKeyboard.write(KEY_MEDIA_MUTE);
        updateDisplay("MUTE / UNMUTE");
      } else if (currentMode == 2) {
        bleKeyboard.write(KEY_MEDIA_PLAY_PAUSE);
        updateDisplay("PLAY / PAUSE");
      }
    }
  }
}