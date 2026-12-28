# Stream3in1

> **[Leggi la documentazione in Italiano (README_IT.md)](README_IT.md)**

**Stream3in1** is a DIY 3-in-1 Bluetooth Low Energy (BLE) macro controller built with an **ESP32-WROOM-32 (CH340C)**, a **0.96" I2C OLED display (SSD1306)**, a **KY-040 rotary encoder**, and a dedicated mode switch button.

You don't need any additional software on your PC.

*(Inspired by the original Streamo project by Ventoron, enhanced with interrupt-driven quadrature encoder reading, advanced debouncing, direct Web/App launch, and dedicated Audio/Media modes).*

---
## Project Gallery

| | |
| :---: | :---: |
| ![Cover 01](Cover_01.jpg) | ![Cover 02](Cover_02.jpg) |
| ![Cover 03](Cover_03.jpg) | ![Cover 04](Cover_04.jpg) |

## Wiring Diagram

![Stream3in1 Wiring Diagram](images/wiring.png)

| Component | Pin | ESP32-WROOM-32 Pin |
| :--- | :--- | :--- |
| **OLED SSD1306** | `VCC` / `+` | `3V3` (3.3V) |
| **OLED SSD1306** | `GND` | `GND` |
| **OLED SSD1306** | `SDA` | `GPIO 21` |
| **OLED SSD1306** | `SCL` | `GPIO 22` |
| **KY-040 Encoder** | `+` | `3V3` (3.3V) |
| **KY-040 Encoder** | `GND` | `GND` |
| **KY-040 Encoder** | `CLK` | `GPIO 32` |
| **KY-040 Encoder** | `DT` | `GPIO 33` |
| **KY-040 Encoder** | `SW` | `GPIO 25` |
| **Mode Button** | `Pin 1` | `GPIO 26` |
| **Mode Button** | `Pin 2` | `GND` |

---

## Operating Modes & Controls

Pressing the **Mode Button (GPIO 26)** cycles through the three modes. Each mode displays a badge in a distinct position on the top bar of the OLED screen for instant visual recognition:

| Mode | OLED Badge Position | Rotate Clockwise | Rotate Counter-Clockwise | Short Press (Click) | Long Press (1.2s) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **APPS** | `[APPS]` (Top-Left) | Next App/Site | Previous App/Site | Open Website (`siteCommand`) | Launch Local App (`appCommand`) |
| **AUDIO** | `[AUDIO]` (Top-Center) | Volume Up | Volume Down | Mute / Unmute | — |
| **MEDIA** | `[MEDIA]` (Top-Right) | Seek Forward (`Right Arrow`) | Seek Backward (`Left Arrow`) | Play / Pause | — |

---

## Arduino IDE Setup (ESP32-WROOM-32 CH340C)

1. **ESP32 Board Core (Important):** Install version **`2.0.11`** of the `esp32` board package by Espressif Systems via *Tools > Board > Boards Manager* (newer 3.x versions may fail to compile with `BleKeyboard`).
2. **Board Settings (*Tools* menu):**
   * **Board:** `ESP32 Dev Module`
   * **Flash Size:** `4MB (32Mb)`
   * **Partition Scheme:** `Huge APP (3MB No OTA/1MB SPIFFS)`
   * **Upload Speed:** `921600` (or `115200` if upload fails)
3. **Required Libraries:**
   * `Adafruit SSD1306` & `Adafruit GFX` (via Library Manager)
   * `ESP32-BLE-Keyboard` by T-vK (install via `.ZIP`)
4. **Firmware Selection:**
   * Use `firmware_ENG/stream3in1/` for standard **US English** keyboard layouts.
   * Use `firmware_ITA/stream3in1/` for **Italian** keyboard layouts.

---

3D Printed parts:
Available on makerworld: https://makerworld.com/it/models/3940968-diy-esp32-deck-volume-media-app-web-launcher#profileId-4587041
## License

Released under the [MIT License](LICENSE) — Copyright (c) 2026 Pierpippo.
