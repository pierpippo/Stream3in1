# Stream3in1 — 3-Mode BLE Controller for ESP32

![Stream3in1 Project](cover_01.jpg)
![Stream3in1 Project](cover_02.jpg)
![Stream3in1 Project](cover_03.jpg)
![Stream3in1 Project](cover_04.jpg)
![Stream3in1 Project](wiring_diagram.jpg)


[🇮🇹 Leggi la documentazione in Italiano](README_IT.md)

**Stream3in1** is a 3-in-1 Bluetooth Low Energy (BLE) macro controller built on the **ESP32-WROOM-32 (CH340C)**, inspired by and expanded from the original [Streamo](https://github.com/VikVentor/streamo_resources) project by Ventoron. It adds a dedicated physical push-button to cycle sequentially through three operating modes using a single KY-040 rotary encoder and a 0.96" SSD1306 OLED display.

---

## ✨ Features & Controls

The active mode indicator shifts horizontally across the top bar of the OLED display (**Left**, **Center**, **Right**) for instant visual recognition without needing to read the label.

| Mode (OLED Position) | Clockwise Rotation (CW) | Counter-Clockwise (CCW) | Short Encoder Press | Long Encoder Press (1.2s) |
| :--- | :--- | :--- | :--- | :--- |
| **`[APPS]`** *(Top Left)* | Next App / Website | Previous App / Website | Open associated **Website** | Launch local **Application** |
| **`[AUDIO]`** *(Top Center)* | Volume Up (`+`) | Volume Down (`-`) | Mute / Unmute Audio | Mute / Unmute Audio |
| **`[MEDIA]`** *(Top Right)* | Seek Forward (`Right Arrow`) | Seek Backward (`Left Arrow`) | Play / Pause Media | Play / Pause Media |

* **Hardware Debounce:** Built-in software filtering prevents accidental clicks caused by mechanical contact bounce while rotating the KY-040 encoder.
* **Plug & Play BLE:** Emulates a standard Bluetooth HID keyboard/media controller (`Stream3in1`)—no background scripts or companion apps required on your PC.

---

## 🛠️ Bill of Materials & Wiring (Pinout)

### Components
* **ESP32-WROOM-32** development board (`ESP-32S` / `ESP32-DevKitC-32`) with CH340C USB-to-Serial chip.
* **0.96" I2C OLED Display** (monochrome, SSD1306 driver, I2C address `0x3C`).
* **KY-040 Rotary Encoder** module with integrated push switch.
* **1x Momentary Tactile Push-Button** (normally open) for mode switching.

### Pinout Table

| Component | Component Pin | ESP32 Pin (GPIO) | Notes |
| :--- | :--- | :--- | :--- |
| **OLED Display SSD1306** | `VCC` / `GND` | `3.3V` / `GND` | 3.3V Power Supply |
| **OLED Display SSD1306** | `SDA` / `SCL` | `GPIO 21` / `GPIO 22` | Standard I2C Bus |
| **KY-040 Encoder** | `+` / `GND` | `3.3V` / `GND` | 3.3V Power Supply |
| **KY-040 Encoder** | `CLK` / `DT` | `GPIO 32` / `GPIO 33` | Quadrature rotation signals |
| **KY-040 Encoder** | `SW` | `GPIO 25` | Integrated switch (`INPUT_PULLUP`) |
| **Mode Switch Button** | `Pin 1` / `Pin 2` | `GPIO 26` / `GND` | Internal pull-up used (no resistor needed) |

---

## ⚙️ Arduino IDE Setup

### 1. CH340C Driver & Board Manager (Version 2.0.11 Required)
1. **CH340C Driver:** Connect the ESP32 via USB-C. If your OS does not recognize the COM port, install the official [WCH CH341SER drivers](http://www.wch-ic.com/downloads/CH341SER_EXE.html).
2. **Board Manager URL:** Open **File > Preferences** and add the following URL to *Additional Boards Manager URLs*:
   ```text
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
3. **Install ESP32 Core `2.0.11`:** Go to **Tools > Board > Boards Manager**, search for `esp32` (by *Espressif Systems*), **strictly select version `2.0.11`** from the dropdown menu, and click **Install**.
   > ⚠️ **Important:** Newer `3.x` versions of the ESP32 core introduce Bluetooth stack changes that cause compilation errors with `BleKeyboard`.

### 2. "Tools" Menu Configuration

| Parameter | Selected Value | Reason |
| :--- | :--- | :--- |
| **Board** | `ESP32 Dev Module` | Standard profile for ESP32-WROOM-32 |
| **Upload Speed** | `921600` *(or `115200`)* | Lower to `115200` if CH340C sync errors occur |
| **CPU Frequency** | `240MHz (WiFi/BT)` | Standard operating frequency |
| **Flash Frequency / Mode** | `80MHz` / `QIO` | Default flash settings |
| **Flash Size** | `4MB (32Mb)` | Standard flash size for WROOM-32 |
| **Partition Scheme** | `Huge APP (3MB No OTA/1MB SPIFFS)` | **Required:** BLE stack exceeds default app partition |
| **Core Debug Level** | `None` | Default setting |
| **PSRAM** | `Disabled` | Standard WROOM-32 has no external PSRAM |
| **Port** | `COMx` *(e.g., COM3)* | Serial port assigned to the CH340C chip |

### 3. Required Libraries & Flashing
1. **Adafruit SSD1306:** Install via **Tools > Manage Libraries** (accept dependencies such as *Adafruit GFX*).
2. **ESP32-BLE-Keyboard:** Download the `.ZIP` archive from [T-vK/ESP32-BLE-Keyboard](https://github.com/T-vK/ESP32-BLE-Keyboard) and install via **Sketch > Include Library > Add .ZIP Library**.
3. **Flashing:** Place `stream3in1.ino` and `apps.h` inside a folder named `stream3in1`, open `stream3in1.ino`, and click **Upload** *(hold the `BOOT` button on the ESP32 if `Connecting...` hangs)*.

---

## 💻 Source Code (US English Keyboard Layout)

> 🇮🇹 *Using an Italian keyboard layout on Windows? Check out [README_IT.md](README_IT.md) for the firmware with Italian character mapping (`printItalian`).*

### `stream3in1.ino`

```cpp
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
```

### `apps.h`

```cpp
#ifndef APPS_H
#define APPS_H

struct App {
  const char* name;
  const char* appCommand;   // Win+R command for local application
  const char* siteCommand;  // Website URL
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

## 🙌 Credits & Acknowledgments
* Inspired by the original **Streamo** concept & base code by [VikVentor / Ventoron](https://github.com/VikVentor/streamo_resources).
* Bluetooth HID functionality powered by [T-vK/ESP32-BLE-Keyboard](https://github.com/T-vK/ESP32-BLE-Keyboard).
