# 🎵 DIY MP3 Player with Animated OLED Lyrics

<a href="https://www.seeedstudio.com/Seeed-Studio-XIAO-RP2040-Plus-p-6932.html" target="_blank"><img src="https://img.shields.io/badge/Board-Seeed%20XIAO%20RP2040%20Plus-2ea44f?style=for-the-badge" alt="Board"></a>
<a href="https://www.seeedstudio.com/Mono-Enclosed-Speaker-2W-6-Ohm-p-2832.html" target="_blank"><img src="https://img.shields.io/badge/Speaker-2W%206%CE%A9%20Enclosed-007ec6?style=for-the-badge" alt="Speaker"></a>
<a href="https://wiki.seeedstudio.com/XIAO-RP2040-with-Arduino/" target="_blank"><img src="https://img.shields.io/badge/IDE-Arduino%20RP2040-00979D?style=for-the-badge&logo=arduino&logoColor=white" alt="Platform"></a>
<a href="https://www.instagram.com/reel/DgP3cJhTWPF/" target="_blank"><img src="https://img.shields.io/badge/Watch%20Demo-Instagram%20Reel-E4405F?style=for-the-badge&logo=instagram&logoColor=white" alt="Instagram Reel"></a>
<a href="LICENSE"><img src="https://img.shields.io/badge/License-MIT-yellow.svg?style=for-the-badge" alt="License"></a>

I built a portable DIY MP3 player with animated OLED lyrics and a built-in speaker! This project features 7 different, beautifully animated OLED visualizers perfectly synced to 4 viral songs, including:
* **"Love Me Not"** by Ravyn Lenae
* **"Dracula"** by Jennie and Tame Impala
* **"No One Noticed"** by The Marías
* **"I Thought I Saw Your Face Today"** by She & Him

You can easily navigate through the tracks and animations using three simple control buttons: **Play/Pause**, **Next**, and **Previous**.

> 🎬 **Watch the Build & Live Demo on Instagram:** <a href="https://www.instagram.com/reel/DgP3cJhTWPF/" target="_blank">**Watch the Reel Here**</a>

---

## 🛠️ Components Needed

| Component | Link / Notes |
| :--- | :--- |
| **Seeed Studio XIAO RP2040 Plus** | <a href="https://www.seeedstudio.com/Seeed-Studio-XIAO-RP2040-Plus-p-6932.html" target="_blank">Buy from Seeed Studio</a> |
| **Mono Enclosed Speaker (2W 6 Ohm)** | <a href="https://www.seeedstudio.com/Mono-Enclosed-Speaker-2W-6-Ohm-p-2832.html" target="_blank">Buy from Seeed Studio</a> |
| **DFRobot DFPlayer Mini** | MP3 audio decoder module |
| **0.96" OLED Display (128x64, I2C)** | SSD1306 |
| **3.7V Li-Po Battery** | Single-cell rechargeable battery |
| **SPST Slide Switch** | Power ON / OFF switch |
| **3x Push Buttons** | Previous, Play/Pause, Next |
| **MicroSD Card** | 32GB or less (formatted as FAT32) |

---

## 🔌 Connection Diagram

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

1. In Arduino IDE, go to **File → Preferences** and add this URL to **Additional Boards Manager URLs**:
   ```text
   https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json
   ```
2. Go to **Tools → Board → Boards Manager**, search for **`arduino-pico`**, and install **Raspberry Pi Pico/RP2040/RP2350** by Earle F. Philhower, III.
3. Open `XIAO_RP2040_MP3_Player/XIAO_RP2040_MP3_Player.ino`.
4. Select **Tools → Board → Raspberry Pi RP2040 Boards → Seeed XIAO RP2040**.
5. Select your COM Port and click **Upload**.

*(Note: If the port doesn't show up, hold the BOOT button while plugging in the USB cable, then click Upload).*

---

## 🤝 Credits & License

* Built by **[@SmartEngineers32](https://github.com/SmartEngineers32)** — <a href="https://www.instagram.com/reel/DgP3cJhTWPF/" target="_blank">Watch the Instagram Reel</a>
* Hardware supported by **<a href="https://www.seeedstudio.com/" target="_blank">Seeed Studio</a>**: <a href="https://www.seeedstudio.com/Seeed-Studio-XIAO-RP2040-Plus-p-6932.html" target="_blank">XIAO RP2040 Plus</a> & <a href="https://www.seeedstudio.com/Mono-Enclosed-Speaker-2W-6-Ohm-p-2832.html" target="_blank">Mono Enclosed Speaker (2W 6 Ohm)</a>
* Licensed under the [MIT License](LICENSE)
