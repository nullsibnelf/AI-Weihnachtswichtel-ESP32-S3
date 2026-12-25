// --- SCHNEEFLOCKEN-SYSTEM ---
#define NUM_FLAKES 5
int flakeX[NUM_FLAKES];
int flakeY[NUM_FLAKES];
int flakeSpeed[NUM_FLAKES];

void initSnow() {
  for (int i = 0; i < NUM_FLAKES; i++) {
    flakeX[i] = random(6, 122);
    flakeY[i] = random(-60, 0);
    flakeSpeed[i] = random(1, 3);
  }
}

void updateAndDrawSnow() {
  for (int i = 0; i < NUM_FLAKES; i++) {
    flakeY[i] += flakeSpeed[i];
    if (random(0, 10) < 4) {
      flakeX[i] += random(-1, 2);
      flakeX[i] = constrain(flakeX[i], 5, 122);
    }
    if (flakeY[i] > 57) {
      flakeY[i] = random(-50, -5);
      flakeX[i] = random(6, 122);
    }
    if (flakeY[i] >= 4 && flakeY[i] <= 56) {
      int x = flakeX[i];
      int y = flakeY[i];
      display.drawPixel(x, y, SSD1306_WHITE);
      display.drawPixel(x - 1, y, SSD1306_WHITE);
      display.drawPixel(x + 1, y, SSD1306_WHITE);
      display.drawPixel(x, y - 1, SSD1306_WHITE);
      display.drawPixel(x, y + 1, SSD1306_WHITE);
    }
  }
}

void setTargetColor(CRGB color) {
  fill_solid(targetLeds, NUM_LEDS, color);
}

void updatePostLedsEffect() {
  if (hasPendingAlarm) {
    uint8_t hue = (millis() / 12) & 0xFF;
    uint8_t pulse = beatsin8(28, 70, 255);
    postLeds[0] = CHSV(hue, 255, pulse);
    postLeds[1] = CHSV(hue + 35, 255, pulse);
  } else {
    postLeds[0] = CRGB::Black;
    postLeds[1] = CRGB::Black;
  }
}

void updateSmoothLeds(uint8_t blendSpeed) {
  for (int i = 0; i < NUM_LEDS; i++) {
    leds[i] = blend(leds[i], targetLeds[i], blendSpeed);
  }
  updatePostLedsEffect();
  FastLED.show();
}

void drawTomteEyes(int mode, int lookX, int lookY, int posX, int posY, bool withSnow) {
  display.clearDisplay();
  int leftX = 36 + posX;
  int rightX = 92 + posX;
  int centerY = 30 + posY;

  if (mode == 1 || mode == 5) {
    display.fillRoundRect(leftX - 13, centerY - 2, 26, 4, 2, SSD1306_WHITE);
    display.fillRoundRect(rightX - 13, centerY - 2, 26, 4, 2, SSD1306_WHITE);
  } else if (mode == 4) {
    display.fillCircle(leftX, centerY + 3, 12, SSD1306_WHITE);
    display.fillCircle(leftX, centerY + 9, 11, SSD1306_BLACK);
    display.fillCircle(rightX, centerY + 3, 12, SSD1306_WHITE);
    display.fillCircle(rightX, centerY + 9, 11, SSD1306_BLACK);
  } else {
    int r = (mode == 2) ? 14 : 12;
    display.fillCircle(leftX, centerY, r, SSD1306_WHITE);
    display.fillCircle(rightX, centerY, r, SSD1306_WHITE);
    display.fillCircle(leftX + lookX, centerY + lookY, 5, SSD1306_BLACK);
    display.fillCircle(rightX + lookX, centerY + lookY, 5, SSD1306_BLACK);
    display.fillCircle(leftX + lookX - 2, centerY + lookY - 2, 2, SSD1306_WHITE);
    display.fillCircle(rightX + lookX - 2, centerY + lookY - 2, 2, SSD1306_WHITE);
    if (mode == 3) {
      display.fillRect(leftX - 14, centerY - 16, 28, 6, SSD1306_BLACK);
      display.fillRect(rightX - 14, centerY - 16, 28, 6, SSD1306_BLACK);
    }
  }

  display.drawRoundRect(0, 0, 128, 64, 8, SSD1306_WHITE);
  display.drawRoundRect(2, 2, 124, 60, 6, SSD1306_WHITE);
  display.fillRect(2, 58, 124, 4, SSD1306_WHITE);
  display.fillRect(61, 3, 6, 55, SSD1306_BLACK);
  display.fillRect(62, 3, 4, 55, SSD1306_WHITE);
  display.fillRect(3, 29, 122, 5, SSD1306_BLACK);
  display.fillRect(3, 30, 122, 3, SSD1306_WHITE);

  if (mode == 5) {
    int step = (millis() / 450) % 4;
    display.setTextColor(SSD1306_WHITE);
    if (step >= 1) { display.setTextSize(1); display.setCursor(74, 20); display.print("z"); }
    if (step >= 2) { display.setTextSize(1); display.setCursor(86, 13); display.print("Z"); }
    if (step >= 3) { display.setTextSize(2); display.setCursor(98, 5); display.print("z"); }
  } else if (withSnow) {
    updateAndDrawSnow();
  }

  display.display();
}

void goToSleepTomte() {
  isSleeping = true;
  displayIsOff = false;
  sleepStartTime = millis();
  setTargetColor(CRGB::Black);
}

void wakeUpTomte() {
  isSleeping = false;
  lastActivityTime = millis();
  if (displayIsOff) {
    display.ssd1306_command(SSD1306_DISPLAYON);
    displayIsOff = false;
  }
  drawTomteEyes(0, 0, 0, 0, -12, true);
}

void handleSleepAnimation() {
  static unsigned long lastSleepFrame = 0;
  if (millis() - lastSleepFrame > 50) {
    lastSleepFrame = millis();
    updateSmoothLeds(25);

    if (!displayIsOff) {
      if (millis() - sleepStartTime < 10000) {
        drawTomteEyes(5, 0, 0, 0, 13, false);
      } else {
        display.clearDisplay();
        display.display();
        display.ssd1306_command(SSD1306_DISPLAYOFF);
        displayIsOff = true;
      }
    }
  }
}

void updateIdleAnimations() {
  static unsigned long lastFlickerTarget = 0;
  if (millis() - lastFlickerTarget > 75) {
    for (int i = 0; i < NUM_LEDS; i++) {
      int flicker = random(-35, 36);
      uint8_t baseB = constrain(75 + flicker, 20, 120);
      uint8_t r = baseB * 2;
      uint8_t g = random(0, baseB / 2);
      targetLeds[i] = CRGB(r, g, 0);
    }
    lastFlickerTarget = millis();
  }

  static unsigned long lastFrame = 0;
  static unsigned long nextEyeAction = 0;
  static int eyeMode = 0;
  static int lookX = 0, lookY = 0;
  static int currentPosX = 0, currentPosY = -12;

  if (millis() - lastFrame > 50) {
    lastFrame = millis();
    updateSmoothLeds(55);

    if (millis() > nextEyeAction) {
      if (eyeMode == 0 && random(0, 10) < 3) {
        eyeMode = 1;
        nextEyeAction = millis() + 140;
      } else {
        eyeMode = 0;
        if (random(0, 10) < 4) {
          int spotsX[] = {0, -8, 8, 0};
          int spotsY[] = {-12, -12, -12, 13};
          int pick = random(0, 4);
          currentPosX = spotsX[pick];
          currentPosY = spotsY[pick];
        }
        lookX = random(-4, 5);
        lookY = random(-3, 4);
        nextEyeAction = millis() + random(1600, 3500);
      }
    }
    drawTomteEyes(eyeMode, lookX, lookY, currentPosX, currentPosY, true);
  }
}
