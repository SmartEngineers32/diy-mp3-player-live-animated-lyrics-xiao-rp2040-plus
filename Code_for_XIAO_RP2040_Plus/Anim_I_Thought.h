/*
 * "I Thought I Saw Your Face" - Calming Lyrics OLED Display
 * ESP8266 + SSD1306 (128x64)
 * 
 * Theme: "Midnight Fireflies & Gentle Waves"
 * - Soft floating firefly particles that drift upward with sine-wave sway
 * - Layered ocean sine waves scrolling along the bottom
 * - Gentle text animations: float-in, soft pulse, dreamy sway
 * - Occasional slow shooting star arcing across the sky
 */

#pragma once
#ifndef ANIM_I_THOUGHT_H
#define ANIM_I_THOUGHT_H

#include <math.h>

extern Adafruit_SSD1306 display;

namespace AnimIThought {

// ============================================================
// FIREFLY SYSTEM
// ============================================================
const int NUM_FIREFLIES = 18;

struct Firefly {
  float x, y;          // Position
  float baseX;         // Original X for sine sway
  float speed;         // Upward drift speed
  float swayAmp;       // Sine sway amplitude
  float swayFreq;      // Sine sway frequency
  float phase;         // Phase offset for uniqueness
  uint8_t brightness;  // 0 = dim dot, 1 = bright dot, 2 = cross
};
Firefly fireflies[NUM_FIREFLIES];

// ============================================================
// FOREST SYSTEM
// ============================================================
float forestOffset1 = 0;  // Background layer
float forestOffset2 = 0;  // Foreground layer

// ============================================================
// SHOOTING STAR
// ============================================================
struct ShootingStar {
  float x, y;
  float dx, dy;
  int trailLen;
  bool active;
  unsigned long spawnTime;
};
ShootingStar star;
unsigned long lastStarTime = 0;

// ============================================================
// LYRIC EFFECTS
// ============================================================
enum Effect {
  EFFECT_NONE = 0,
  EFFECT_FLOAT,     // Gentle slide-up into position + soft bob
  EFFECT_PULSE,     // Soft size pulse (breathe in/out)
  EFFECT_DREAMY,    // Slow horizontal sway like a memory
  EFFECT_EMPHASIS,  // Slightly larger, gentle glow box
  EFFECT_WHISPER    // Small, delicate, centered
};

// ============================================================
// LYRIC DATA
// ============================================================
struct Lyric {
  unsigned long delayBeforeMs;
  unsigned long durationMs;
  const char* word;
  Effect effect;
  uint8_t size;
  unsigned long calculatedStartTime;
};

// =========================================================================
// THE LYRICS TIMELINE - Slow, deliberate pacing for a calming song
// =========================================================================
Lyric lyrics[] = {
  // --- Phrase 1: "I thought I saw your face today" ---
  { 0, 1000, "I thought", EFFECT_FLOAT, 2, 0 },
  { 0, 800, "I saw", EFFECT_FLOAT, 2, 0 },
  { 0, 600, "your face", EFFECT_PULSE, 2, 0 },
  { 0, 800, "today", EFFECT_EMPHASIS, 2, 0 },

  // --- Phrase 2: "But I just turned my head away" ---
  { 600, 400, "But I", EFFECT_FLOAT, 2, 0 },
  { 0, 300, "just", EFFECT_FLOAT, 2, 0 },
  { 0, 400, "turned", EFFECT_DREAMY, 2, 0 },
  { 0, 800, "my head", EFFECT_FLOAT, 2, 0 },
  { 0, 600, "away", EFFECT_EMPHASIS, 2, 0 },

  // --- Phrase 3: "Your face against the trees" ---
  { 600, 600, "Your face", EFFECT_PULSE, 2, 0 },
  { 100, 500, "against", EFFECT_FLOAT, 2, 0 },
  { 100, 500, "the", EFFECT_WHISPER, 2, 0 },
  { 0, 700, "trees", EFFECT_EMPHASIS, 2, 0 },

  // --- Phrase 4: "But I just see the memories as they come" ---
  { 600, 400, "But I", EFFECT_FLOAT, 2, 0 },
  { 0, 400, "just", EFFECT_FLOAT, 2, 0 },
  { 0, 800, "see the", EFFECT_FLOAT, 2, 0 },
  { 0, 1000, "memories", EFFECT_DREAMY, 2, 0 },
  { 200, 500, "as they", EFFECT_WHISPER, 2, 0 },
  { 0, 1500, "come", EFFECT_PULSE, 2, 0 },

  // --- Phrase 5: "As they come" (echo / repeat) ---
  { 1200, 600, "As they", EFFECT_WHISPER, 2, 0 },
  { 0, 1200, "come", EFFECT_EMPHASIS, 2, 0 },

  // --- Phrase 6: "And I couldn't help but fall in love again" ---
  { 1200, 800, "And I", EFFECT_FLOAT, 2, 0 },
  { 0, 600, "couldn't", EFFECT_FLOAT, 2, 0 },
  { 0, 600, "help but", EFFECT_FLOAT, 2, 0 },
  { 0, 600, "fall in", EFFECT_DREAMY, 2, 0 },
  { 0, 900, "love", EFFECT_EMPHASIS, 3, 0 },
  { 0, 1200, "again", EFFECT_PULSE, 2, 0 },

  // --- Phrase 7: "No, I couldn't help but fall in love again" ---
  { 1200, 800, "No,", EFFECT_WHISPER, 2, 0 },
  { 0, 300, "I", EFFECT_FLOAT, 2, 0 },
  { 0, 600, "couldn't", EFFECT_FLOAT, 2, 0 },
  { 0, 600, "help but", EFFECT_FLOAT, 2, 0 },
  { 0, 600, "fall in", EFFECT_DREAMY, 2, 0 },
  { 0, 800, "love", EFFECT_EMPHASIS, 3, 0 },
  { 0, 900, "again", EFFECT_PULSE, 2, 0 },
};
const int numLyrics = sizeof(lyrics) / sizeof(Lyric);

unsigned long startTime = 0;
bool isPlaying = true;
unsigned long TOTAL_LOOP_TIME = 0;
int lastLyricIdx = -1;

// ============================================================
// FORWARD DECLARATIONS
// ============================================================
void resetFirefly(int i);
void drawFireflies(bool lyricActive);
void drawForest();
void drawShootingStar(bool lyricActive);
void drawLyric(const Lyric& l, float progress, unsigned long now);

// ============================================================
// SETUP
// ============================================================
void setupAnim() {
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextWrap(false);

  // Initialize Fireflies
  for (int i = 0; i < NUM_FIREFLIES; i++) {
    resetFirefly(i);
    // Scatter them across the screen initially
    fireflies[i].y = random(0, 64);
  }

  // Initialize Shooting Star
  star.active = false;
  lastStarTime = millis();

  // Calculate timeline
  unsigned long runningTime = 0;
  for (int i = 0; i < numLyrics; i++) {
    runningTime += lyrics[i].delayBeforeMs;
    lyrics[i].calculatedStartTime = runningTime;
    runningTime += lyrics[i].durationMs;
  }
  TOTAL_LOOP_TIME = runningTime + 4000;  // Extra pause before loop

  startTime = millis();
}

// ============================================================
// MAIN LOOP
// ============================================================
void loopAnim() {
  if (!isPlaying) return;

  unsigned long now = millis() - startTime;
  if (now > TOTAL_LOOP_TIME) {
    startTime = millis();
    now = 0;
    lastLyricIdx = -1;
  }

  display.clearDisplay();

  // Find current lyric
  int currentLyricIdx = -1;
  for (int i = 0; i < numLyrics; i++) {
    if (now >= lyrics[i].calculatedStartTime && now <= (lyrics[i].calculatedStartTime + lyrics[i].durationMs)) {
      currentLyricIdx = i;
      break;
    }
  }

  bool lyricActive = (currentLyricIdx != -1);
  Effect currentEffect = lyricActive ? lyrics[currentLyricIdx].effect : EFFECT_NONE;
  float progress = 0.0;
  if (lyricActive) {
    float elapsed = now - lyrics[currentLyricIdx].calculatedStartTime;
    progress = elapsed / (float)lyrics[currentLyricIdx].durationMs;
  }

  // Detect new lyric for shooting star timing
  if (currentLyricIdx != lastLyricIdx) {
    lastLyricIdx = currentLyricIdx;
  }

  // ---- DRAW BACKGROUND LAYERS ----
  drawFireflies(lyricActive);
  drawForest();
  drawShootingStar(lyricActive);

  // ---- DRAW LYRICS ON TOP ----
  if (currentLyricIdx != -1) {
    drawLyric(lyrics[currentLyricIdx], progress, now);
  }

  display.display();
}

// ============================================================
// FIREFLY FUNCTIONS
// ============================================================
void resetFirefly(int i) {
  fireflies[i].x = random(4, 128 - 4);
  fireflies[i].baseX = fireflies[i].x;
  fireflies[i].y = 64 + random(5, 30);        // Spawn below screen
  fireflies[i].speed = 0.15 + (random(0, 100) / 200.0);  // 0.15 to 0.65
  fireflies[i].swayAmp = 3.0 + random(0, 80) / 10.0;     // 3 to 11 px
  fireflies[i].swayFreq = 0.005 + random(0, 50) / 10000.0;
  fireflies[i].phase = random(0, 628) / 100.0;  // 0 to 2*PI
  fireflies[i].brightness = random(0, 3);
}

void drawFireflies(bool lyricActive) {
  unsigned long t = millis();

  for (int i = 0; i < NUM_FIREFLIES; i++) {
    Firefly& f = fireflies[i];

    // Drift upward
    f.y -= f.speed;

    // Sine sway
    f.x = f.baseX + sin(t * f.swayFreq + f.phase) * f.swayAmp;

    // Reset if off top of screen
    if (f.y < -5) {
      resetFirefly(i);
    }

    // Don't draw if off screen
    if (f.x < 0 || f.x >= 128 || f.y < 0 || f.y >= 64 - 10) continue;

    int px = (int)f.x;
    int py = (int)f.y;

    // Pulsing brightness: cycle between dim and bright
    float pulse = (sin(t * 0.003 + f.phase) + 1.0) / 2.0;  // 0.0 to 1.0

    if (pulse > 0.7) {
      // Bright: draw a small cross/sparkle
      display.drawPixel(px, py, WHITE);
      display.drawPixel(px - 1, py, WHITE);
      display.drawPixel(px + 1, py, WHITE);
      display.drawPixel(px, py - 1, WHITE);
      display.drawPixel(px, py + 1, WHITE);
    } else if (pulse > 0.3) {
      // Medium: 3 pixels
      display.drawPixel(px, py, WHITE);
      display.drawPixel(px + 1, py, WHITE);
      display.drawPixel(px, py - 1, WHITE);
    } else {
      // Dim: single pixel
      display.drawPixel(px, py, WHITE);
    }
  }
}

// ============================================================
// BACKGROUND ART FUNCTIONS
// ============================================================
void drawForest() {
  // First, draw a black block for the base of the forest to cover fireflies behind it
  display.fillRect(0, 64 - 6, 128, 6, BLACK);

  // Draw pine trees spaced across the screen
  for (int x = 0; x < 128; x += 5) {
    // Pseudo-random height using sine math so it stays static every frame
    int treeHeight = 10 + (int)(sin(x * 0.9) * 4.0 + cos(x * 0.3) * 6.0);
    int yTop = 64 - treeHeight;

    // Clear behind the tree so fireflies are hidden
    display.fillRect(x - 3, yTop, 7, treeHeight, BLACK);

    // Draw trunk
    display.drawLine(x, yTop, x, 64 - 1, WHITE);

    // Draw branches (triangle shape)
    display.drawLine(x - 1, yTop + 2, x + 1, yTop + 2, WHITE);
    display.drawLine(x - 2, yTop + 4, x + 2, yTop + 4, WHITE);
    if (treeHeight > 10) {
      display.drawLine(x - 3, yTop + 7, x + 3, yTop + 7, WHITE);
    }
    if (treeHeight > 15) {
      display.drawLine(x - 4, yTop + 11, x + 4, yTop + 11, WHITE);
    }
  }

  // Dithered mist layer at the very bottom
  for (int x = 0; x < 128; x++) {
    for (int y = 64 - 4; y < 64; y++) {
      if ((x + y) % 2 == 0) display.drawPixel(x, y, WHITE);
    }
  }
}

// ============================================================
// SHOOTING STAR
// ============================================================
void drawShootingStar(bool lyricActive) {
  unsigned long now = millis();

  // Spawn a new star every ~6 seconds, only during quiet moments
  if (!star.active && (now - lastStarTime > 6000) && !lyricActive) {
    star.x = random(0, 30);
    star.y = random(2, 15);
    star.dx = 1.2 + random(0, 100) / 100.0;  // 1.2 to 2.2
    star.dy = 0.3 + random(0, 50) / 100.0;   // 0.3 to 0.8
    star.trailLen = 6;
    star.active = true;
    star.spawnTime = now;
    lastStarTime = now;
  }

  if (star.active) {
    // Draw trail
    for (int t = 0; t < star.trailLen; t++) {
      int tx = (int)(star.x - star.dx * t);
      int ty = (int)(star.y - star.dy * t);
      if (tx >= 0 && tx < 128 && ty >= 0 && ty < 64) {
        display.drawPixel(tx, ty, WHITE);
      }
    }
    // Bright head
    int hx = (int)star.x;
    int hy = (int)star.y;
    if (hx >= 0 && hx < 128 && hy >= 0 && hy < 64) {
      display.drawPixel(hx, hy, WHITE);
      if (hx + 1 < 128) display.drawPixel(hx + 1, hy, WHITE);
      if (hy + 1 < 64) display.drawPixel(hx, hy + 1, WHITE);
    }

    star.x += star.dx;
    star.y += star.dy;

    // Deactivate when off screen
    if (star.x > 128 + 10 || star.y > 64) {
      star.active = false;
    }
  }
}

// ============================================================
// LYRIC DRAWING
// ============================================================
void drawLyric(const Lyric& l, float progress, unsigned long now) {
  int textSize = l.size;
  int offsetX = 0;
  int offsetY = 0;

  // --- Apply calming effects ---
  if (l.effect == EFFECT_FLOAT) {
    // Gentle slide-up: starts 8px below and floats to center over first 30%
    if (progress < 0.3) {
      float slideProgress = progress / 0.3;
      offsetY = (int)((1.0 - slideProgress) * 8);
    }
    // Then gentle bob
    else {
      offsetY = (int)(sin(now * 0.004) * 1.5);
    }
  } else if (l.effect == EFFECT_PULSE) {
    // Soft breathing: text gently grows and shrinks
    float breath = sin(progress * PI * 2.0);  // One full breath cycle
    if (breath > 0.5 && textSize < 3) {
      textSize = l.size + 1;
    }
  } else if (l.effect == EFFECT_DREAMY) {
    // Slow horizontal sway like a fading memory
    offsetX = (int)(sin(now * 0.003) * 4);
    offsetY = (int)(cos(now * 0.002) * 1.5);
  } else if (l.effect == EFFECT_EMPHASIS) {
    // Steady, slightly larger, with a gentle pulse in box
    if (progress < 0.2) {
      // Quick fade-in: slide from below
      float slideProgress = progress / 0.2;
      offsetY = (int)((1.0 - slideProgress) * 6);
    }
  } else if (l.effect == EFFECT_WHISPER) {
    // Small and delicate, slight upward drift
    offsetY = (int)(sin(now * 0.002) * 1.0);
  }

  // Soft rounded box with padding
  int padX = 6;
  int padY = 4;

  // Calculate text position
  display.setTextSize(textSize);
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(l.word, 0, 0, &x1, &y1, &w, &h);

  // Safety: if too wide with padding, shrink
  if (w > 128 - (padX * 2) - 4) {
    textSize = max(1, textSize - 1);
    display.setTextSize(textSize);
    display.getTextBounds(l.word, 0, 0, &x1, &y1, &w, &h);
  }

  int drawX = (128 - w) / 2 + offsetX;
  int drawY = (64 - h) / 2 + offsetY - 8;  // Shifted up to avoid taller waves

  // --- Draw text background box ---
  // Black fill for readability
  display.fillRoundRect(drawX - padX, drawY - padY, w + padX * 2, h + padY * 2, 4, BLACK);

  // Thin elegant border
  display.drawRoundRect(drawX - padX, drawY - padY, w + padX * 2, h + padY * 2, 4, WHITE);

  // For EMPHASIS, draw a second slightly larger border for a "glow" effect
  if (l.effect == EFFECT_EMPHASIS) {
    display.drawRoundRect(drawX - padX - 2, drawY - padY - 2, w + padX * 2 + 4, h + padY * 2 + 4, 5, WHITE);
  }

  // Draw text
  display.setTextColor(WHITE);
  display.setCursor(drawX, drawY);
  display.print(l.word);
}

} // namespace AnimIThought

#endif // ANIM_I_THOUGHT_H
