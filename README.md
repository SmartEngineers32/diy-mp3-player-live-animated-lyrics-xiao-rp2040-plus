# 🎵 DIY Portable MP3 Player with Animated OLED Lyrics — Seeed Studio XIAO RP2040 Plus

[![Board](https://img.shields.io/badge/Board-Seeed%20XIAO%20RP2040%20Plus-2ea44f?style=for-the-badge)](https://www.seeedstudio.com/Seeed-Studio-XIAO-RP2040-Plus-p-6932.html)
[![Speaker](https://img.shields.io/badge/Speaker-2W%206%CE%A9%20Enclosed-007ec6?style=for-the-badge)](https://www.seeedstudio.com/Mono-Enclosed-Speaker-2W-6-Ohm-p-2832.html)
[![Platform](https://img.shields.io/badge/IDE-Arduino%20RP2040-00979D?style=for-the-badge&logo=arduino&logoColor=white)](https://wiki.seeedstudio.com/XIAO-RP2040-with-Arduino/)
[![Instagram Reel](https://img.shields.io/badge/Watch%20Demo-Instagram%20Reel-E4405F?style=for-the-badge&logo=instagram&logoColor=white)](https://www.instagram.com/reel/DgP3cJhTWPF/)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg?style=for-the-badge)](LICENSE)

Build a pocket-sized, battery-powered **DIY MP3 Player with Animated OLED Lyrics** using the **[Seeed Studio XIAO RP2040 Plus](https://www.seeedstudio.com/Seeed-Studio-XIAO-RP2040-Plus-p-6932.html)**, **DFPlayer Mini**, **0.96" OLED Display**, and **[Seeed Studio Mono Enclosed Speaker (2W 6 Ohm)](https://www.seeedstudio.com/Mono-Enclosed-Speaker-2W-6-Ohm-p-2832.html)**!

> 🎬 **Watch the Build & Live Test on Instagram:** [**Watch the Reel Here**](https://www.instagram.com/reel/DgP3cJhTWPF/)

---

## ✨ Features

* **7 Synced OLED Lyric Animations** across **4 songs**:
  * *"Love Me Not"* — Ravyn Lenae (Frame animation + Procedural lyrics)
  * *"Dracula"* — Jennie & Tame Impala (3 unique procedural visualizers)
  * *"No One Noticed"* — The Marías (Frame animation)
  * *"I Thought I Saw Your Face Today"* — She & Him (Procedural fireflies & lyrics)
* **3 Tactile Controls:** **Previous**, **Play/Pause** (with synchronized lyric pause/resume), and **Next** + automatic track advance.
* **Truly Portable & Rechargeable:** Runs on a single 3.7V Li-Po battery with **no external charging module (like TP4056) needed** — powered by the XIAO RP2040 Plus's built-in battery charger!
* **Crisp 2W Audio:** Paired with the [Mono Enclosed Speaker (2W 6 Ohm)](https://www.seeedstudio.com/Mono-Enclosed-Speaker-2W-6-Ohm-p-2832.html) for clear, punchy sound in a compact footprint.

> 💡 Looking for the original ESP8266 / Shrike-Fi version? Check out my previous repository: [diy-mp3-player-with-animated-oled-lyrics](https://github.com/SmartEngineers32/diy-mp3-player-with-animated-oled-lyrics).

---

## 🛠️ Components Needed

| Qty | Component | Link / Notes |
| :-: | :--- | :--- |
| **1** | **Seeed Studio XIAO RP2040 Plus** | [**Buy from Seeed Studio**](https://www.seeedstudio.com/Seeed-Studio-XIAO-RP2040-Plus-p-6932.html) *(Provided for this build)* |
| **1** | **Mono Enclosed Speaker - 2W 6 Ohm** | [**Buy from Seeed Studio**](https://www.seeedstudio.com/Mono-Enclosed-Speaker-2W-6-Ohm-p-2832.html) *(Provided for this build)* |
| **1** | **DFRobot DFPlayer Mini** | MP3 audio decoder module |
| **1** | **0.96" I2C OLED Display** | 128×64 SSD1306 (4-pin: GND, VCC, SCL, SDA) |
| **1** | **3.7V Li-Po / Li-ion Battery** | Single-cell 3.7V (4.2V full charge), e.g., 700mAh |
| **1** | **SPST Slide Switch** | Main power ON/OFF switch |
| **3** | **Tactile Push Buttons** | Previous, Play/Pause, Next |
| **1** | **MicroSD Card** | 32GB or smaller (formatted as **FAT32**) |

---

## 🚀 About the Seeed Studio XIAO RP2040 Plus (Upgrades Over XIAO RP2040)

Both boards share the same thumb-sized **21 × 17.8 mm** footprint, **Raspberry Pi RP2040** dual-core Arm Cortex-M0+ processor (up to **133 MHz**), **264 KB SRAM**, and **2 MB onboard Flash** — so your code runs just as fast and smoothly.

However, the **[XIAO RP2040 Plus](https://www.seeedstudio.com/Seeed-Studio-XIAO-RP2040-Plus-p-6932.html)** adds major hardware upgrades that make portable battery projects much cleaner:

| Feature | Standard XIAO RP2040 | **XIAO RP2040 Plus (Upgraded)** |
| :--- | :--- | :--- |
| **MCU / Memory** | RP2040 • 133 MHz • 264 KB SRAM • 2 MB Flash | RP2040 • 133 MHz • 264 KB SRAM • 2 MB Flash |
| **Digital I/O Pins** | 11 GPIO pins (14 edge pins total) | **26 GPIO pins** (adds **15 extra pads** on the back/sides; 29 pads total) |
| **Interfaces** | 1× I2C, 1× UART, 1× SPI, SWD | **2× I2C** (adds `I2C1` on `D13`/`D14`), 1× UART, 1× SPI, SWD, **`USB_D+`/`USB_D−` pads** |
| **Battery Charger (PMIC)** | ❌ None | ✅ **Built-in `SGM40567` Li-ion Charger IC** + **Charge LED** + **`BAT+`/`BAT−` pads** |
| **Backflow Protection** | ❌ No | ✅ **BAT-to-3V3 Backflow Protection** |
| **Battery Voltage Sense** | ❌ Not supported | ✅ **Software Battery Monitoring** via `BAT_EN` (`GPIO24`) & `A3` (`GPIO29`) |
| **Onboard LEDs** | Power LED, User R/G/B LEDs, RGB LED | Power LED, **Charge LED**, User LED (`GPIO25`), Flat-top **WS2812B RGB LED** |

---

## 🔋 Why No TP4056 Charging Module Is Needed

1. **Built-in Battery Charging (`BAT+` / `BAT−`):**  
   Unlike the older XIAO RP2040, the **XIAO RP2040 Plus** integrates an onboard **`SGM40567-4.2XG/TR`** single-cell Li-ion charger IC and backflow protection right on the PCB. Connecting the 3.7V battery to the **`BAT+`** and **`BAT−`** pads on the back lets you recharge the battery directly via the XIAO's **USB-C port** — saving space, cost, and eliminating a bulky TP4056 module.
2. **Why DFPlayer `VCC` Connects Directly to the Battery (After the Switch):**  
   * The XIAO's internal 3.3V regulator is rated for up to 500 mA. Driving loud speaker peaks through the `3V3` pin can cause voltage dips or random resets.
   * Since the DFPlayer Mini supports **3.2V to 5.0V** (4.2V typical), powering its `VCC` directly from the 3.7V–4.2V battery (after the slide switch) delivers clean, high-current power for **full 2W speaker volume** while keeping the 3.3V rail rock-solid for the RP2040 and OLED display.
   * **Charging Note:** Because the slide switch sits between the battery `+` lead and the `BAT+` pad, keep the switch **ON** while charging via USB-C so the battery remains connected to the onboard charger.

---

## 🔌 Circuit Diagram & Wiring

![Seeed Studio XIAO RP2040 Plus MP3 Player Circuit Diagram with OLED, DFPlayer Mini, and 2W 6 Ohm Speaker](assets/xiao-rp2040-plus-mp3-player-circuit-diagram.png)

### Pin Connection Table

| Component | Component Pin | XIAO RP2040 Plus Pin | Notes |
| :--- | :--- | :--- | :--- |
| **0.96" OLED** | `VCC` | `3V3` | 3.3V regulated power |
| | `GND` | `GND` | Common ground |
| | `SDA` | `D4` (`GPIO6`) | Hardware I2C SDA |
| | `SCL` | `D5` (`GPIO7`) | Hardware I2C SCL |
| **DFPlayer Mini** | `VCC` | **Battery `+`** *(via Switch)* | 3.7V–4.2V direct battery power |
| | `GND` | `GND` | Common ground |
| | `RX` | `D6` (`GPIO0` / TX) | Hardware UART TX *(optional 1kΩ resistor in series)* |
| | `TX` | `D7` (`GPIO1` / RX) | Hardware UART RX |
| | `SPK_1` / `SPK_2` | **Speaker `+` / `−`** | Connect to the [2W 6Ω Enclosed Speaker](https://www.seeedstudio.com/Mono-Enclosed-Speaker-2W-6-Ohm-p-2832.html) |
| **Buttons** | **Prev** | `D0` (`GPIO26`) | Other leg to `GND` (`INPUT_PULLUP`) |
| | **Play / Pause** | `D1` (`GPIO27`) | Other leg to `GND` (`INPUT_PULLUP`) |
| | **Next** | `D2` (`GPIO28`) | Other leg to `GND` (`INPUT_PULLUP`) |
| **Battery & Switch** | **Battery `−`** | `BAT−` *(back pad)* & `GND` | Common ground |
| | **Battery `+`** | **Slide Switch** → `BAT+` & DFPlayer `VCC` | Switches power to both XIAO and DFPlayer |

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
   * *First-time / Bootloader Tip:* If no port shows up, hold the **BOOT (B)** button while plugging in the USB-C cable (an `RPI-RP2` drive will appear), then click **Upload**.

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
