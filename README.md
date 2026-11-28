# 🎵 DIY Portable MP3 Player with Live Animated OLED Lyrics

[![Board](https://img.shields.io/badge/Board-Seeed%20XIAO%20RP2040%20Plus-2ea44f?style=for-the-badge)](https://www.seeedstudio.com/Seeed-Studio-XIAO-RP2040-Plus-p-6932.html)
[![Speaker](https://img.shields.io/badge/Speaker-2W%206%CE%A9%20Enclosed-007ec6?style=for-the-badge)](https://www.seeedstudio.com/Mono-Enclosed-Speaker-2W-6-Ohm-p-2832.html)
[![Platform](https://img.shields.io/badge/IDE-Arduino%20RP2040-00979D?style=for-the-badge&logo=arduino&logoColor=white)](https://wiki.seeedstudio.com/XIAO-RP2040-with-Arduino/)
[![Instagram Reel](https://img.shields.io/badge/Watch%20Demo-Instagram%20Reel-E4405F?style=for-the-badge&logo=instagram&logoColor=white)](https://www.instagram.com/reel/DgP3cJhTWPF/)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg?style=for-the-badge)](LICENSE)

A pocket-sized, rechargeable **DIY MP3 Player with Live Animated OLED Lyrics** built with the **[Seeed Studio XIAO RP2040 Plus](https://www.seeedstudio.com/Seeed-Studio-XIAO-RP2040-Plus-p-6932.html)**, **DFPlayer Mini**, **0.96" SSD1306 OLED Display**, and **[Seeed Studio Mono Enclosed Speaker (2W 6 Ohm)](https://www.seeedstudio.com/Mono-Enclosed-Speaker-2W-6-Ohm-p-2832.html)**!

> 🎬 **Watch the Build & Live Demo on Instagram:** [**Watch the Reel Here**](https://www.instagram.com/reel/DgP3cJhTWPF/)

---

## ✨ Features

* **7 Synced OLED Lyric Animations** across **4 songs**:
  * *"Love Me Not"* — Ravyn Lenae (Frame animation + Procedural lyrics)
  * *"Dracula"* — Jennie & Tame Impala (3 unique procedural visualizers)
  * *"No One Noticed"* — The Marías (Frame animation)
  * *"I Thought I Saw Your Face Today"* — She & Him (Procedural fireflies & lyrics)
* **3 Tactile Controls:** **Previous**, **Play/Pause** (with synchronized lyric pause/resume), and **Next** + auto track advance.
* **Rechargeable & Portable:** Powered by a 3.7V Li-Po battery charged directly through the XIAO RP2040 Plus's USB-C port.
* **Crisp 2W Audio:** Powered by the enclosed 2W 6Ω chamber speaker for loud, punchy sound in a compact build.

---

## 🛠️ Components Needed

| Qty | Component | Link / Notes |
| :-: | :--- | :--- |
| **1** | **Seeed Studio XIAO RP2040 Plus** | [**Buy from Seeed Studio**](https://www.seeedstudio.com/Seeed-Studio-XIAO-RP2040-Plus-p-6932.html) |
| **1** | **Mono Enclosed Speaker - 2W 6 Ohm** | [**Buy from Seeed Studio**](https://www.seeedstudio.com/Mono-Enclosed-Speaker-2W-6-Ohm-p-2832.html) |
| **1** | **DFRobot DFPlayer Mini** | MP3 audio decoder module |
| **1** | **0.96" I2C OLED Display** | 128×64 SSD1306 (GND, VCC, SCL, SDA) |
| **1** | **3.7V Li-Po / Li-ion Battery** | Single-cell 3.7V (e.g. 500mAh – 1000mAh) |
| **1** | **SPST Slide Switch** | Power ON / OFF switch |
| **3** | **Tactile Push Buttons** | Previous, Play/Pause, Next |
| **1** | **MicroSD Card** | 32GB or smaller (formatted as **FAT32**) |

---

## 🔌 Circuit Diagram & Wiring

![Seeed Studio XIAO RP2040 Plus MP3 Player Circuit Diagram](assets/xiao-rp2040-plus-mp3-player-circuit-diagram.png)

### Pin Connection Table

| Component | Component Pin | XIAO RP2040 Plus Pin | Notes |
| :--- | :--- | :--- | :--- |
| **0.96" OLED** | `VCC` | `3V3` | 3.3V regulated power |
| | `GND` | `GND` | Common ground |
| | `SDA` | `D4` (`GPIO6`) | Hardware I2C SDA |
| | `SCL` | `D5` (`GPIO7`) | Hardware I2C SCL |
| **DFPlayer Mini** | `VCC` | **Battery `+`** *(via Switch)* | Direct 3.7V–4.2V battery power for maximum volume |
| | `GND` | `GND` | Common ground |
| | `RX` | `D6` (`GPIO0` / TX) | Hardware UART TX *(optional 1kΩ resistor in series)* |
| | `TX` | `D7` (`GPIO1` / RX) | Hardware UART RX |
| | `SPK_1` / `SPK_2` | **Speaker `+` / `−`** | Connect to the [2W 6Ω Enclosed Speaker](https://www.seeedstudio.com/Mono-Enclosed-Speaker-2W-6-Ohm-p-2832.html) |
| **Buttons** | **Prev** | `D0` (`GPIO26`) | Other leg to `GND` (`INPUT_PULLUP`) |
| | **Play / Pause** | `D1` (`GPIO27`) | Other leg to `GND` (`INPUT_PULLUP`) |
| | **Next** | `D2` (`GPIO28`) | Other leg to `GND` (`INPUT_PULLUP`) |
| **Battery & Switch** | **Battery `−`** | `BAT−` *(back pad)* & `GND` | Common ground |
| | **Battery `+`** | **Slide Switch** → `BAT+` & DFPlayer `VCC` | Keep switch **ON** when charging via USB-C |

---

## 💾 SD Card Setup

1. Format your MicroSD card (32GB or less) to **FAT32**.
2. Copy the entire **`mp3`** folder from this repository directly to the **root** of your SD card.
3. Keep the filenames as `0001.mp3` through `0007.mp3` inside `/mp3/` so each song stays synced with its OLED animation.

---

## 💻 Arduino IDE Setup & Upload

1. **Add RP2040 Board Support:**
   * Open Arduino IDE → **File → Preferences**.
   * Paste this URL into **Additional Boards Manager URLs**:
     ```text
     https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json
     ```
   * Open **Tools → Board → Boards Manager**, search for **`arduino-pico`**, and install **Raspberry Pi Pico/RP2040/RP2350** by Earle F. Philhower, III.
2. **Install Required Libraries** (via **Sketch → Include Library → Manage Libraries**):
   * `Adafruit GFX Library` by *Adafruit*
   * `Adafruit SSD1306` by *Adafruit*
   * `DFRobotDFPlayerMini` by *DFRobot*
3. **Upload the Sketch:**
   * Open `XIAO_RP2040_MP3_Player/XIAO_RP2040_MP3_Player.ino`.
   * Go to **Tools → Board → Raspberry Pi RP2040 Boards → Seeed XIAO RP2040**.
   * Select your COM Port and click **Upload**.
   * *Tip:* If no port shows up initially, hold the **BOOT (B)** button while plugging in the USB-C cable (an `RPI-RP2` drive will appear), then click **Upload**.

---

## 📁 Repository Structure

```text
├── assets/
│   └── xiao-rp2040-plus-mp3-player-circuit-diagram.png
├── mp3/
│   ├── 0001.mp3 ... 0007.mp3
├── XIAO_RP2040_MP3_Player/
│   ├── XIAO_RP2040_MP3_Player.ino
│   ├── Anim_LoveMeNot_Frames.h & frames_loveMeNot.h
│   ├── Anim_NoOneNoticed_Frames.h & frames_noOneNoticed.h
│   ├── Anim_Dracula.h / Anim_Dracula_Lyrics.h / Anim_Dracula_V2.h
│   ├── Anim_I_Thought.h
│   └── Anim_LoveMeNot_Display.h
├── .gitignore
├── LICENSE
└── README.md
```

---

## 🤝 Credits & License

* Built by **[@SmartEngineers32](https://github.com/SmartEngineers32)** — [Watch the Instagram Reel](https://www.instagram.com/reel/DgP3cJhTWPF/)
* Hardware featured in collaboration with **[Seeed Studio](https://www.seeedstudio.com/)**: [XIAO RP2040 Plus](https://www.seeedstudio.com/Seeed-Studio-XIAO-RP2040-Plus-p-6932.html) & [Mono Enclosed Speaker 2W 6 Ohm](https://www.seeedstudio.com/Mono-Enclosed-Speaker-2W-6-Ohm-p-2832.html)
* Licensed under the [MIT License](LICENSE)
