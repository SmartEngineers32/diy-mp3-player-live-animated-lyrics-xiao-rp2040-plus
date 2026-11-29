# 🎵 DIY MP3 Player with Animated OLED Lyrics

[![Board](https://img.shields.io/badge/Main%20Board-Seeed%20XIAO%20RP2040%20Plus-2ea44f?style=for-the-badge)](https://www.seeedstudio.com/Seeed-Studio-XIAO-RP2040-Plus-p-6932.html)
![Also Supports](https://img.shields.io/badge/Also%20Supports-ESP32%20%7C%20C3%20SuperMini%20%7C%20ESP8266-6f42c1?style=for-the-badge)
[![Speaker](https://img.shields.io/badge/Speaker-2W%206%CE%A9%20Enclosed-007ec6?style=for-the-badge)](https://www.seeedstudio.com/Mono-Enclosed-Speaker-2W-6-Ohm-p-2832.html)
[![Platform](https://img.shields.io/badge/IDE-Arduino%20RP2040-00979D?style=for-the-badge&logo=arduino&logoColor=white)](https://wiki.seeedstudio.com/XIAO-RP2040-with-Arduino/)
[![Instagram Reel](https://img.shields.io/badge/Watch%20Demo-Instagram%20Reel-E4405F?style=for-the-badge&logo=instagram&logoColor=white)](https://www.instagram.com/reel/DgP3cJhTWPF/)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg?style=for-the-badge)](LICENSE)

> 💡 **Don't have the XIAO RP2040 Plus? No worries!** Ready-to-upload code and wiring for **Classic ESP32**, **ESP32-C3 SuperMini**, and **NodeMCU ESP8266** are also included right in this repository (`Code_for_ESP32`, `Code_for_ESP32_C3_SuperMini`, `Code_for_ESP8266`).

I built a portable DIY MP3 player with animated OLED lyrics and a built-in speaker! This project features 7 different, beautifully animated OLED visualizers perfectly synced to 4 viral songs, including:
* **"Love Me Not"** by Ravyn Lenae
* **"Dracula"** by Jennie and Tame Impala
* **"No One Noticed"** by The Marías
* **"I Thought I Saw Your Face Today"** by She & Him

You can easily navigate through the tracks and animations using three simple control buttons: **Play/Pause**, **Next**, and **Previous**.

> 🎬 **Watch the Build & Live Demo on Instagram:** [**Watch the Reel Here**](https://www.instagram.com/reel/DgP3cJhTWPF/)

---

### ⚡ Why the XIAO RP2040 Plus?
I chose the **Seeed Studio XIAO RP2040 Plus** for this build because of its ultra-compact thumb-sized form factor and its **built-in battery charger**. You can solder a 3.7V Li-Po battery directly to the back battery pads and recharge it straight through the board's USB-C port — no external charging module (like a TP4056) required!

---

## 🛠️ Components Needed

| Component | Link / Notes |
| :--- | :--- |
| **Seeed Studio XIAO RP2040 Plus** | [Buy from Seeed Studio](https://www.seeedstudio.com/Seeed-Studio-XIAO-RP2040-Plus-p-6932.html) *(or use ESP32 / ESP32-C3 / ESP8266)* |
| **Mono Enclosed Speaker (2W 6 Ohm)** | [Buy from Seeed Studio](https://www.seeedstudio.com/Mono-Enclosed-Speaker-2W-6-Ohm-p-2832.html) |
| **DFRobot DFPlayer Mini** | MP3 audio decoder module |
| **0.96" OLED Display (128x64, I2C)** | SSD1306 |
| **3.7V Li-Po Battery** | Single-cell rechargeable battery |
| **SPST Slide Switch** | Power ON / OFF switch |
| **3x Push Buttons** | Previous, Play/Pause, Next |
| **MicroSD Card** | 32GB or less (formatted as FAT32) |

---

## 🔌 Connection Diagram (XIAO RP2040 Plus)

![Seeed Studio XIAO RP2040 Plus MP3 Player Circuit Diagram](assets/xiao-rp2040-plus-mp3-player-circuit-diagram.png)

| Component | Connection |
| :--- | :--- |
| **OLED VCC** | `3V3` |
| **OLED GND** | `GND` |
| **OLED SDA** | `D4` |
| **OLED SCL** | `D5` |
| **DFPlayer VCC** | Battery `+` *(via Switch)* |
| **DFPlayer GND** | `GND` |
| **DFPlayer RX** | `D6` |
| **DFPlayer TX** | `D7` |
| **DFPlayer SPK1** | Speaker `+` Wire |
| **DFPlayer SPK2** | Speaker `−` Wire |
| **Prev Button** | `D0` (Connect other leg to `GND`) |
| **Play/Pause Button** | `D1` (Connect other leg to `GND`) |
| **Next Button** | `D2` (Connect other leg to `GND`) |
| **Battery −** | `BAT−` (Back pad) and `GND` |
| **Battery +** | Slide Switch → `BAT+` and DFPlayer `VCC` |

*(Note: Keep the slide switch ON while charging via USB-C).*

---

## 🔄 Wiring for Other Boards (Optional)

If you are building this with an **ESP32**, **ESP32-C3 SuperMini**, or **NodeMCU ESP8266**, open the matching folder and wire the pins below *(connect the other leg of all 3 buttons to `GND`, and Speaker `+` / `−` to DFPlayer `SPK1` / `SPK2`)*:

| Component | Classic ESP32 | ESP32-C3 SuperMini | NodeMCU ESP8266 |
| :--- | :--- | :--- | :--- |
| **Code Folder** | `Code_for_ESP32` | `Code_for_ESP32_C3_SuperMini` | `Code_for_ESP8266` |
| **OLED VCC / GND** | `3V3` / `GND` | `3V3` / `GND` | `3V3` / `GND` |
| **OLED SDA / SCL** | `GPIO 21` / `GPIO 22` | `GPIO 5` / `GPIO 6` | `D2` / `D1` |
| **DFPlayer VCC / GND** | `5V (VIN)` / `GND` | `5V` / `GND` | `5V (VIN)` / `GND` |
| **DFPlayer RX** | `GPIO 17 (TX2)` | `GPIO 10` | `D3` |
| **DFPlayer TX** | `GPIO 16 (RX2)` | `GPIO 7` | `D4` |
| **Prev Button** | `GPIO 25` | `GPIO 0` | `D5` |
| **Play/Pause Button** | `GPIO 26` | `GPIO 1` | `D6` |
| **Next Button** | `GPIO 27` | `GPIO 3` | `D7` |

---

## 💾 SD Card Setup (Audio Files)

The animations in the code are perfectly synchronized to specific music files.

1. Format your MicroSD card to **FAT32**.
2. Download the `mp3` folder from this repository.
3. Copy the entire `mp3` folder directly to the **root** of your SD card.
4. Insert the SD card into the DFPlayer Mini.

*(Note: Keep the files named `0001.mp3`, `0002.mp3`, etc. inside the `mp3` folder so the DFPlayer reads them correctly).*

---

## 📚 Libraries to Install

Search for and install these via the **Arduino IDE Library Manager**:
1. **Adafruit GFX Library** by *Adafruit*
2. **Adafruit SSD1306** by *Adafruit*
3. **DFRobotDFPlayerMini** by *DFRobot*

---

## 💻 Arduino IDE Setup & Upload

### For Seeed Studio XIAO RP2040 Plus:
1. In Arduino IDE, go to **File → Preferences** and add this URL to **Additional Boards Manager URLs**:
   ```text
   https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json
   ```
2. Go to **Tools → Board → Boards Manager**, search for **`arduino-pico`**, and install **Raspberry Pi Pico/RP2040/RP2350** by Earle F. Philhower, III.
3. Open `Code_for_XIAO_RP2040_Plus/Code_for_XIAO_RP2040_Plus.ino`.
4. Select **Tools → Board → Raspberry Pi RP2040 Boards → Seeed XIAO RP2040**.
5. Select your COM Port and click **Upload**. *(If the port doesn't show up, hold the BOOT button while plugging in the USB cable, then click Upload).*

### For ESP32 / ESP32-C3 SuperMini / ESP8266:
* Open the `.ino` file inside your board's folder, select **ESP32 Dev Module** *(for Classic ESP32)*, **ESP32C3 Dev Module** *(for C3 SuperMini)*, or **NodeMCU 1.0 (ESP-12E Module)** *(for ESP8266)* under **Tools → Board**, and click **Upload**.

---

## 🤝 Credits & License

* Built by **[@SmartEngineers32](https://github.com/SmartEngineers32)** — [Watch the Instagram Reel](https://www.instagram.com/reel/DgP3cJhTWPF/)
* Hardware supported by **[Seeed Studio](https://www.seeedstudio.com/)**: [XIAO RP2040 Plus](https://www.seeedstudio.com/Seeed-Studio-XIAO-RP2040-Plus-p-6932.html) & [Mono Enclosed Speaker (2W 6 Ohm)](https://www.seeedstudio.com/Mono-Enclosed-Speaker-2W-6-Ohm-p-2832.html)
* Licensed under the [MIT License](LICENSE)
