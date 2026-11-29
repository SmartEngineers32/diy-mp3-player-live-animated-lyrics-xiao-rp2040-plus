#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DFRobotDFPlayerMini.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

// Define the global display object used by all animation namespaces
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// =========================================================================
// Seeed Studio XIAO RP2040 / XIAO RP2040 Plus Pinout Configuration
// =========================================================================
// Buttons (Active LOW with internal pull-ups):
// Pin 1 (D0 / GPIO 26) -> Previous Track
// Pin 2 (D1 / GPIO 27) -> Play / Pause
// Pin 3 (D2 / GPIO 28) -> Next Track
#define BTN_PREV       D0
#define BTN_PLAY_PAUSE D1
#define BTN_NEXT       D2

// DFPlayer Mini Hardware UART Pins (Serial1 / UART0):
// Pin 7 (D6 / GPIO 0) TX -> Connects to DFPlayer RX (1k resistor recommended)
// Pin 8 (D7 / GPIO 1) RX -> Connects to DFPlayer TX
#define DFPLAYER_TX_PIN D6
#define DFPLAYER_RX_PIN D7

// OLED Display Hardware I2C Pins (Wire / I2C1):
// Pin 5 (D4 / GPIO 6) SDA -> Connects to OLED SDA
// Pin 6 (D5 / GPIO 7) SCL -> Connects to OLED SCL
#define OLED_SDA_PIN    D4
#define OLED_SCL_PIN    D5

DFRobotDFPlayerMini myDFPlayer;

// --- Animation / State Management ---
int currentAnimationIndex = 0;
const int TOTAL_ANIMATIONS = 7;
bool hasStarted = false;
bool isPlaying = false;
unsigned long pauseStartTime = 0;

// Debouncing and State variables
unsigned long lastDebounceTimePlay = 0;
unsigned long lastDebounceTimeNext = 0;
unsigned long lastDebounceTimePrev = 0;
bool isPlayPressed = false;
bool isNextPressed = false;
bool isPrevPressed = false;
unsigned long lastTrackChangeTime = 0; // Cooldown for DFPlayer signals
const unsigned long debounceDelay = 200; // 200ms debounce to prevent multiple triggers

// --- Include all animations ---
// The original track / animation sequence:
// 0: loveMeNotOledLyrics (Frames)
// 1: dracula_lyrics (Procedural)
// 2: noOneNoticedOledLyrics (Frames)
// 3: i_thought_i_saw_your_face (Procedural)
// 4: dracula (Procedural)
// 5: loveMeNotOledLyricsDisplay (Procedural)
// 6: dracula_V2 (Procedural)

#include "Anim_LoveMeNot_Frames.h"
#include "Anim_Dracula.h"
#include "Anim_NoOneNoticed_Frames.h"
#include "Anim_I_Thought.h"
#include "Anim_Dracula_Lyrics.h"
#include "Anim_LoveMeNot_Display.h"
#include "Anim_Dracula_V2.h"

void switchAnimation(int index) {
  display.clearDisplay();
  
  // Force the display color inversion back to normal.
  // If an animation is interrupted while flashing inverted, this resets it.
  display.invertDisplay(false); 
  display.display();
  
  // Call the setup function for the newly selected animation
  switch (index) {
    case 0: AnimLoveMeNotFrames::setupAnim(); break;
    case 1: AnimDraculaLyrics::setupAnim(); break;
    case 2: AnimNoOneNoticedFrames::setupAnim(); break;
    case 3: AnimIThought::setupAnim(); break;
    case 4: AnimDracula::setupAnim(); break;
    case 5: AnimLoveMeNotDisplay::setupAnim(); break;
    case 6: AnimDraculaV2::setupAnim(); break;
  }
}

void setup() {
  Serial.begin(115200); 
  
  // Initialize HardwareSerial for DFPlayer (RP2040 uses Serial1 / UART0)
  Serial1.setTX(DFPLAYER_TX_PIN);
  Serial1.setRX(DFPLAYER_RX_PIN);
  Serial1.begin(9600);

  // Initialize Buttons
  pinMode(BTN_PLAY_PAUSE, INPUT_PULLUP);
  pinMode(BTN_NEXT, INPUT_PULLUP);
  pinMode(BTN_PREV, INPUT_PULLUP);

  // Initialize Hardware I2C and OLED
  Wire.setSDA(OLED_SDA_PIN);
  Wire.setSCL(OLED_SCL_PIN);
  Wire.begin();
  // Fast I2C (400kHz) for high framerates
  Wire.setClock(400000); 

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }

  // --- Radar Sweep Boot Animation ---
  display.clearDisplay();
  
  // Expand a circle from the center until it covers the screen
  for (int r = 1; r <= 72; r += 4) {
    display.fillCircle(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, r, WHITE);
    display.display();
    delay(20);
  }
  
  // Flash back to black
  display.clearDisplay();
  display.display();
  delay(150); // dramatic pause
  
  // Burn text onto screen (Minimalist Divider)
  display.drawLine(0, 35, 127, 35, WHITE); // The divider line
  display.setTextSize(2);
  display.setTextColor(WHITE);
  // Center "MP3 PLAYER" (10 chars * 12 pixels width = 120 width). (128 - 120) / 2 = 4
  display.setCursor(4, 15);
  display.print("MP3 PLAYER");
  
  // Show LOADING while hardware boots
  display.setTextSize(1);
  // Center "LOADING..." (10 chars * 6 pixels = 60 width). (128 - 60) / 2 = 34
  display.setCursor(34, 45);
  display.print("LOADING...");
  display.display();

  // Give the DFPlayer extra time to boot up
  delay(1500);

  // CRITICAL FIX: isACK = false
  // This prevents the MCU from freezing if the DFPlayer misses a command!
  if (!myDFPlayer.begin(Serial1, false, false)) {
    display.clearDisplay();
    display.setCursor(10, 30);
    display.print("DFPlayer Error!");
    display.display();
    delay(2000);
  } else {
    delay(100);
    myDFPlayer.volume(30);  // Set volume to MAX (Range: 0 ~ 30)
    delay(100);
  }

  // Leave the splash screen visible. The loop() will handle the waiting state.
}

void loop() {
  unsigned long currentMillis = millis();

  if (!hasStarted) {
    // Waiting State
    static unsigned long lastBlinkTime = 0;
    static bool showText = true;
    
    // Blink every 800ms
    if (currentMillis - lastBlinkTime > 800) {
      showText = !showText;
      lastBlinkTime = currentMillis;
      
      display.clearDisplay();
      
      // Draw static "MP3 PLAYER" text with Minimalist Divider
      display.drawLine(0, 35, 127, 35, WHITE);
      display.setTextSize(2);
      display.setTextColor(WHITE);
      display.setCursor(4, 15);
      display.print("MP3 PLAYER");
      
      if (showText) {
        display.setTextSize(1);
        // Center "PRESS TO START" (14 chars * 6 pixels = 84 width)
        // (128 - 84) / 2 = 22
        display.setCursor(22, 45);
        display.print("PRESS TO START");
      }
      display.display();
    }
    
    // Check ANY Button to officially start the device
    if (digitalRead(BTN_PLAY_PAUSE) == LOW || digitalRead(BTN_NEXT) == LOW || digitalRead(BTN_PREV) == LOW) {
      if (currentMillis - lastDebounceTimePlay > debounceDelay) {
        hasStarted = true;
        isPlaying = true;
        
        display.clearDisplay();
        display.display();
        
        myDFPlayer.playMp3Folder(currentAnimationIndex + 1); 
        delay(100);
        switchAnimation(currentAnimationIndex); // Initializes timers
        
        // Reset all debouncers so we don't accidentally skip tracks immediately
        lastDebounceTimePlay = currentMillis;
        lastDebounceTimeNext = currentMillis;
        lastDebounceTimePrev = currentMillis;
        lastTrackChangeTime = currentMillis;
        
        // Prevent button actions from firing immediately after starting if a button is held down
        isPlayPressed = (digitalRead(BTN_PLAY_PAUSE) == LOW);
        isNextPressed = (digitalRead(BTN_NEXT) == LOW);
        isPrevPressed = (digitalRead(BTN_PREV) == LOW);
      }
    }
    
    return; // Do not run the rest of the loop while waiting
  }

  // --- Button Logic (Non-blocking) ---
  
  // Play / Pause Button
  if (digitalRead(BTN_PLAY_PAUSE) == LOW) {
    if (!isPlayPressed && (currentMillis - lastDebounceTimePlay > debounceDelay)) {
      isPlayPressed = true;
      isPlaying = !isPlaying; // Toggle play state
      
      if (!isPlaying) {
        // Just paused
        myDFPlayer.pause();
        pauseStartTime = currentMillis;
        
        AnimDracula::isPlaying = false;
        AnimIThought::isPlaying = false;
        AnimDraculaLyrics::isPlaying = false;
        AnimLoveMeNotDisplay::isPlaying = false;
        AnimDraculaV2::isPlaying = false;
      } else {
        // Just resumed
        myDFPlayer.start();
        unsigned long pausedDuration = currentMillis - pauseStartTime;
        
        // Shift start times forward so the animation doesn't skip ahead
        AnimDracula::startTime += pausedDuration;
        AnimIThought::startTime += pausedDuration;
        AnimDraculaLyrics::startTime += pausedDuration;
        AnimLoveMeNotDisplay::startTime += pausedDuration;
        AnimDraculaV2::startTime += pausedDuration;
        
        // Shift frame timers for frame-based animations
        AnimLoveMeNotFrames::lastFrameTime += pausedDuration;
        AnimNoOneNoticedFrames::lastFrameTime += pausedDuration;
        
        AnimDracula::isPlaying = true;
        AnimIThought::isPlaying = true;
        AnimDraculaLyrics::isPlaying = true;
        AnimLoveMeNotDisplay::isPlaying = true;
        AnimDraculaV2::isPlaying = true;
      }
      
      lastDebounceTimePlay = currentMillis;
    }
  } else {
    isPlayPressed = false;
  }

  // Next Button
  if (digitalRead(BTN_NEXT) == LOW) {
    if (!isNextPressed && (currentMillis - lastDebounceTimeNext > debounceDelay)) {
      isNextPressed = true;
      currentAnimationIndex++;
      if (currentAnimationIndex >= TOTAL_ANIMATIONS) {
        currentAnimationIndex = 0; // Wrap around
      }
      myDFPlayer.playMp3Folder(currentAnimationIndex + 1);
      switchAnimation(currentAnimationIndex);
      
      // If we were paused, changing tracks forces playback to resume
      isPlaying = true;
      AnimDracula::isPlaying = true;
      AnimIThought::isPlaying = true;
      AnimDraculaLyrics::isPlaying = true;
      AnimLoveMeNotDisplay::isPlaying = true;
      AnimDraculaV2::isPlaying = true;
      
      lastDebounceTimeNext = currentMillis;
      lastTrackChangeTime = currentMillis;
    }
  } else {
    isNextPressed = false;
  }

  // Previous Button
  if (digitalRead(BTN_PREV) == LOW) {
    if (!isPrevPressed && (currentMillis - lastDebounceTimePrev > debounceDelay)) {
      isPrevPressed = true;
      currentAnimationIndex--;
      if (currentAnimationIndex < 0) {
        currentAnimationIndex = TOTAL_ANIMATIONS - 1; // Wrap around backwards
      }
      myDFPlayer.playMp3Folder(currentAnimationIndex + 1);
      delay(100);
      switchAnimation(currentAnimationIndex);
      
      // If we were paused, changing tracks forces playback to resume
      isPlaying = true;
      AnimDracula::isPlaying = true;
      AnimIThought::isPlaying = true;
      AnimDraculaLyrics::isPlaying = true;
      AnimLoveMeNotDisplay::isPlaying = true;
      AnimDraculaV2::isPlaying = true;
      
      lastDebounceTimePrev = currentMillis;
      lastTrackChangeTime = currentMillis;
    }
  } else {
    isPrevPressed = false;
  }

  // --- Track Finish Detection (Auto-Advance & Dead Space Fix) ---
  // We constantly listen to the audio chip. The exact millisecond the song finishes,
  // we instantly snap to the next track. This completely overrides any leftover animation
  // frames and eliminates all "dead space".
  if (isPlaying && myDFPlayer.available()) {
    if (myDFPlayer.readType() == DFPlayerPlayFinished) {
      // Cooldown of 2 seconds to ignore spammy DFPlayer signals and prevent double-skips
      if (currentMillis - lastTrackChangeTime > 2000) {
        currentAnimationIndex++;
        if (currentAnimationIndex >= TOTAL_ANIMATIONS) {
          currentAnimationIndex = 0; // Wrap around to the first track
        }
        display.clearDisplay();
        display.display();
        myDFPlayer.playMp3Folder(currentAnimationIndex + 1);
        delay(100);
        switchAnimation(currentAnimationIndex);
        
        lastTrackChangeTime = currentMillis;
      }
    }
  }

  // --- Run Active Animation ---
  if (isPlaying) {
    switch (currentAnimationIndex) {
      case 0: AnimLoveMeNotFrames::loopAnim(); break;
      case 1: AnimDraculaLyrics::loopAnim(); break;
      case 2: AnimNoOneNoticedFrames::loopAnim(); break;
      case 3: AnimIThought::loopAnim(); break;
      case 4: AnimDracula::loopAnim(); break;
      case 5: AnimLoveMeNotDisplay::loopAnim(); break;
      case 6: AnimDraculaV2::loopAnim(); break;
    }
  }
}
