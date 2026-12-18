#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <ESP_I2S.h>
#include <FastLED.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ==========================================
// 1. HIER DEINE DATEN & EINSTELLUNGEN EINTRAGEN
// ==========================================
const char* ssid = "DEIN_WLAN_NAME";
const char* password = "DEIN_WLAN_PASSWORT";
const char* serverUrl = "http://192.168.178"; // <-- Deine ioBroker-IP + :1880/talk!
#define NUM_LEDS 12
#define MAX_LED_BRIGHTNESS 35                               // Helligkeit der LEDs (0 bis 255)
#define AUTO_SLEEP_MINUTES 5                                // Nach wie vielen Minuten Inaktivität Tomte einschläft (0 = aus)
// ==========================================

#define I2S_MIC_WS 4
#define I2S_MIC_SCK 5
#define I2S_MIC_SD 6

#define I2S_SPK_LRC 7
#define I2S_SPK_BCLK 15
#define I2S_SPK_DIN 16

#define OLED_SDA 8
#define OLED_SCL 9
#define LED_DATA 10

#define BOOT_BUTTON_PIN 0   // Eingebauter BOOT-Knopf (zum Debuggen)
#define DOOR_BUTTON_PIN 12  // Tür-Taster / Reed-Kontakt (gegen GND)
#define SLEEP_BUTTON_PIN 13 // Schlaf-/Wach-Taster (gegen GND)

CRGB leds[NUM_LEDS];
CRGB targetLeds[NUM_LEDS];
Adafruit_SSD1306 display(128, 64, &Wire, -1);
I2SClass i2sMic;
I2SClass i2sSpk;

const int sampleRate = 16000;
const int maxRecordSeconds = 8;
const int bufferSize = sampleRate * maxRecordSeconds * 2;
uint8_t* audioBuffer;

// --- SCHLAFMODUS-VARIABLEN ---
bool isSleeping = false;
bool displayIsOff = false;
unsigned long sleepStartTime = 0;
unsigned long lastActivityTime = 0;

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

void updateSmoothLeds(uint8_t blendSpeed = 25) {
  for (int i = 0; i < NUM_LEDS; i++) {
    leds[i] = blend(leds[i], targetLeds[i], blendSpeed);
  }
  FastLED.show();
}

bool isTalkPressed() {
  return (digitalRead(BOOT_BUTTON_PIN) == LOW || digitalRead(DOOR_BUTTON_PIN) == LOW);
}

// --- WICHTEL-FENSTER MIT AUGEN, SCHNEE & SCHLAF-ANIMATION ---
void drawTomteEyes(int mode, int lookX = 0, int lookY = 0, int posX = 0, int posY = 0, bool withSnow = true) {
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
    if (step >= 1) {
      display.setTextSize(1);
      display.setCursor(74, 20);
      display.print("z");
    }
    if (step >= 2) {
      display.setTextSize(1);
      display.setCursor(86, 13);
      display.print("Z");
    }
    if (step >= 3) {
      display.setTextSize(2);
      display.setCursor(98, 5);
      display.print("z");
    }
  } else if (withSnow) {
    updateAndDrawSnow();
  }

  display.display();
}

void startMic() {
  i2sMic.setPins(I2S_MIC_SCK, I2S_MIC_WS, -1, I2S_MIC_SD);
  i2sMic.begin(I2S_MODE_STD, sampleRate, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO, I2S_STD_SLOT_LEFT);
}

void writeWavHeader(uint8_t* header, int dataSize) {
  int fileSize = dataSize + 36;
  memcpy(header, "RIFF", 4);
  *(int*)(header + 4) = fileSize;
  memcpy(header + 8, "WAVEfmt ", 8);
  *(int*)(header + 16) = 16;
  *(short*)(header + 20) = 1;
  *(short*)(header + 22) = 1;
  *(int*)(header + 24) = sampleRate;
  *(int*)(header + 28) = sampleRate * 2;
  *(short*)(header + 32) = 2;
  *(short*)(header + 34) = 16;
  memcpy(header + 36, "data", 4);
  *(int*)(header + 40) = dataSize;
}

void setup() {
  Serial.begin(115200);
  pinMode(BOOT_BUTTON_PIN, INPUT_PULLUP);
  pinMode(DOOR_BUTTON_PIN, INPUT_PULLUP);
  pinMode(SLEEP_BUTTON_PIN, INPUT_PULLUP);
  initSnow();

  FastLED.addLeds<WS2812B, LED_DATA, GRB>(leds, NUM_LEDS);
  FastLED.setBrightness(MAX_LED_BRIGHTNESS);
  FastLED.setMaxPowerInVoltsAndMilliamps(5, 350);

  fill_solid(leds, NUM_LEDS, CRGB::Black);
  setTargetColor(CRGB::Blue);
  for (int i = 0; i < 20; i++) {
    updateSmoothLeds(30);
    delay(15);
  }

  Wire.begin(OLED_SDA, OLED_SCL);
  Wire.setClock(400000);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  drawTomteEyes(1, 0, 0, 0, -12, false);

  audioBuffer = (uint8_t*)ps_malloc(bufferSize + 44);
  if (!audioBuffer) audioBuffer = (uint8_t*)malloc(bufferSize + 44);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  startMic();
  lastActivityTime = millis();
  drawTomteEyes(0, 0, 0, 0, -12, true);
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

void loop() {
  static bool lastSleepBtn = HIGH;
  bool currentSleepBtn = digitalRead(SLEEP_BUTTON_PIN);
  if (lastSleepBtn == HIGH && currentSleepBtn == LOW) {
    delay(40);
    if (digitalRead(SLEEP_BUTTON_PIN) == LOW) {
      if (!isSleeping) {
        goToSleepTomte();
      } else {
        wakeUpTomte();
      }
    }
  }
  lastSleepBtn = currentSleepBtn;

  if (isSleeping && isTalkPressed()) {
    wakeUpTomte();
  }

  if (isSleeping) {
    static unsigned long lastSleepFrame = 0;
    if (millis() - lastSleepFrame > 80) {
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
    return;
  }

  if (AUTO_SLEEP_MINUTES > 0 && (millis() - lastActivityTime > (unsigned long)AUTO_SLEEP_MINUTES * 60000UL)) {
    goToSleepTomte();
    return;
  }

  static unsigned long lastFlickerTarget = 0;
  if (millis() - lastFlickerTarget > 220) {
    for (int i = 0; i < NUM_LEDS; i++) {
      uint8_t flicker = random(45, 85);
      targetLeds[i] = CRGB(flicker, flicker * 0.55, flicker * 0.1);
    }
    lastFlickerTarget = millis();
  }

  static unsigned long lastFrame = 0;
  static unsigned long nextEyeAction = 0;
  static int eyeMode = 0;
  static int lookX = 0, lookY = 0;
  static int currentPosX = 0, currentPosY = -12;

  if (millis() - lastFrame > 65) {
    lastFrame = millis();
    updateSmoothLeds(20);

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

  if (isTalkPressed() && audioBuffer != NULL) {
    lastActivityTime = millis();
    setTargetColor(CRGB::Green);
    drawTomteEyes(2, 0, -2, 0, -12, false);

    int recordedBytes = 0;
    while (isTalkPressed() && recordedBytes < bufferSize) {
      size_t bytesRead = i2sMic.readBytes((char*)(audioBuffer + 44 + recordedBytes), 512);
      recordedBytes += bytesRead;
      if (recordedBytes % 2048 == 0) updateSmoothLeds(35);
    }

    if (recordedBytes > 8000) {
      setTargetColor(CRGB::Purple);
      for (int i = 0; i < 12; i++) {
        updateSmoothLeds(40);
        delay(10);
      }
      drawTomteEyes(3, 4, -3, 0, -12, false);
      writeWavHeader(audioBuffer, recordedBytes);
      sendAudioToTomte(audioBuffer, recordedBytes + 44);
    }
    lastActivityTime = millis();
  }
}

void sendAudioToTomte(uint8_t* data, int len) {
  WiFiClient client;
  HTTPClient http;
  http.setTimeout(25000);

  if (http.begin(client, serverUrl)) {
    String boundary = "----ESP32Boundary";
    http.addHeader("Content-Type", "multipart/form-data; boundary=" + boundary);

    String head = "--" + boundary + "\r\nContent-Disposition: form-data; name=\"file\"; filename=\"voice.wav\"\r\nContent-Type: audio/wav\r\n\r\n";
    String tail = "\r\n--" + boundary + "--\r\n";

    int totalLen = head.length() + len + tail.length();
    uint8_t* postBody = (uint8_t*)ps_malloc(totalLen);
    if (!postBody) postBody = (uint8_t*)malloc(totalLen);

    if (postBody) {
      memcpy(postBody, head.c_str(), head.length());
      memcpy(postBody + head.length(), data, len);
      memcpy(postBody + head.length() + len, tail.c_str(), tail.length());

      int httpCode = http.POST(postBody, totalLen);
      free(postBody);

      if (httpCode == 200) {
        drawTomteEyes(4, 0, 0, 0, -12, false);

        setTargetColor(CRGB(120, 50, 0));
        for (int i = 0; i < 10; i++) {
          updateSmoothLeds(35);
          delay(10);
        }

        http.setTimeout(1500);
        client.setTimeout(1500);

        i2sMic.end();
        delay(20);
        i2sSpk.setPins(I2S_SPK_BCLK, I2S_SPK_LRC, I2S_SPK_DIN, -1);
        i2sSpk.begin(I2S_MODE_STD, 24000, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO);
        delay(40);

        int totalLenAudio = http.getSize();
        WiFiClient* stream = http.getStreamPtr();

        unsigned long startWait = millis();
        while (stream->available() < 1024 && millis() - startWait < 1000) {
          delay(5);
        }

        uint8_t wavHeader[44];
        stream->readBytes(wavHeader, 44);

        int bytesPlayed = 44;
        uint8_t buf[1024];
        unsigned long lastData = millis();
        float smoothLevel = 30.0;

        while ((totalLenAudio < 0 || bytesPlayed < totalLenAudio) && (millis() - lastData < 1200)) {
          if (stream->available()) {
            size_t n = stream->readBytes(buf, sizeof(buf));
            if (n > 0) {
              i2sSpk.write(buf, n);
              bytesPlayed += n;
              lastData = millis();

              int16_t* samples = (int16_t*)buf;
              float rawLevel = constrain(abs(samples[0]) / 60.0, 25.0, 140.0);
              smoothLevel = (smoothLevel * 0.75) + (rawLevel * 0.25);

              setTargetColor(CRGB((uint8_t)smoothLevel, (uint8_t)(smoothLevel * 0.45), 0));
              updateSmoothLeds(45);
            }
          } else if (!http.connected()) {
            break;
          } else {
            delay(2);
          }
        }

        i2sSpk.end();
        delay(20);
        startMic();
      } else {
        setTargetColor(CRGB::Red);
        for (int i = 0; i < 15; i++) {
          updateSmoothLeds(40);
          delay(10);
        }
        drawTomteEyes(1, 0, 0, 0, -12, false);
        delay(2000);
      }
    }
    http.end();
  }
}
