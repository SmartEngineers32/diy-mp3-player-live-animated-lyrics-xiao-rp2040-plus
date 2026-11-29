#pragma once
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

extern Adafruit_SSD1306 display;

namespace AnimNoOneNoticedFrames {
  #include "frames_noOneNoticed.h"
  
  const int TOTAL_FRAMES = 199;
  const int ANIMATION_DELAY_MS = 100;
  unsigned long lastFrameTime = 0;
  int currentFrame = 0;

  void setupAnim() {
    currentFrame = 0;
    lastFrameTime = 0;
  }

  void loopAnim() {
    if (millis() - lastFrameTime >= ANIMATION_DELAY_MS) {
      lastFrameTime = millis();
      display.clearDisplay();
      
      // Access the array directly since it's defined inside this namespace
      display.drawBitmap(0, 0, epd_bitmap_allArray[currentFrame], 128, 64, 1);
      display.display();
      
      currentFrame++;
      if (currentFrame >= TOTAL_FRAMES) currentFrame = 0;
    }
  }
}
