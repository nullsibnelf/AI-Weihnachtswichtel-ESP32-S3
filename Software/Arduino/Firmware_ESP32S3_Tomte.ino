
#include <WiFi.h>
#include <HTTPClient.h>
#include <WebServer.h>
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
const char* serverUrl = "http://DEINE_IOBROKER_IP:1880/talk";  // <-- Deine ioBroker-IP anpassen!
#define NUM_LEDS 12                                            // 12 LEDs im transparenten Lagerfeuer
#define NUM_POST_LEDS 2                                        // 2 LEDs im Briefkasten
#define MAX_LED_BRIGHTNESS 35                                  // Maximale Gesamthelligkeit (0 bis 255)
#define AUTO_SLEEP_MINUTES 5                                   // Nach wie vielen Minuten Inaktivität Tomte einschläft (0 = aus)

// --- LAGERFEUER-FARBEN (RGB-Werte 0 bis 255) ---
const CRGB FIRE_COLOR_LOW  = CRGB(255, 20, 0);                 // Glut-Farbe (tiefes Rot)
const CRGB FIRE_COLOR_HIGH = CRGB(255, 175, 0);                // Flammen-Farbe (warmes Gelb-Orange)
// ==========================================

#define I2S_MIC_WS 4
#define I2S_MIC_SCK 5
#define I2S_MIC_SD 6

#define I2S_SPK_LRC 7
#define I2S_SPK_BCLK 15
#define I2S_SPK_DIN 16
#define I2S_SPK_SD 17       // Shutdown-Pin (SD) des MAX98357A auf GPIO 17

#define OLED_SDA 8
#define OLED_SCL 9
#define LED_DATA 10         // Datenpin für die 12 Lagerfeuer-LEDs
#define POST_LED_DATA 11    // Datenpin für die 2 Briefkasten-LEDs

#define BOOT_BUTTON_PIN 0   // Eingebauter BOOT-Knopf (parallel zum Lagerfeuer)
#define FIRE_BUTTON_PIN 12  // Sprech-Taster unter dem transparenten Lagerfeuer (gegen GND)
#define POST_BUTTON_PIN 13  // Briefkasten-Taster zum Abhören der Termin-Ansage (gegen GND)

CRGB leds[NUM_LEDS];
CRGB targetLeds[NUM_LEDS];
CRGB postLeds[NUM_POST_LEDS];

Adafruit_SSD1306 display(128, 64, &Wire, -1);
I2SClass i2sMic;
I2SClass i2sSpk;
WebServer server(80);

const int sampleRate = 16000;
const int maxRecordSeconds = 8;
const int bufferSize = sampleRate * maxRecordSeconds * 2;
uint8_t* audioBuffer;

// --- SCHLAFMODUS- & WICHTELPOST-VARIABLEN ---
bool isSleeping = false;
bool displayIsOff = false;
unsigned long sleepStartTime = 0;
unsigned long lastActivityTime = 0;

bool hasPendingAlarm = false;          // True, solange Wichtelpost im Briefkasten wartet
int alarmPlayCount = 0;                // Zählt, wie oft die Alarm-MP3 schon abgespielt wurde (max. 5)
unsigned long lastAlarmSoundTime = 0;  // Zeitpunkt der letzten Alarm-MP3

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

void updateSmoothLeds(uint8_t blendSpeed = 25) {
  for (int i = 0; i < NUM_LEDS; i++) {
    leds[i] = blend(leds[i], targetLeds[i], blendSpeed);
  }
  updatePostLedsEffect();
  FastLED.show();
}

bool isFirePressed() {
  return (digitalRead(BOOT_BUTTON_PIN) == LOW || digitalRead(FIRE_BUTTON_PIN) == LOW);
}

bool isPostPressed() {
  return (digitalRead(POST_BUTTON_PIN) == LOW);
}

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
    if (step >= 1) { display.setTextSize(1); display.setCursor(74, 20); display.print("z"); }
    if (step >= 2) { display.setTextSize(1); display.setCursor(86, 13); display.print("Z"); }
    if (step >= 3) { display.setTextSize(2); display.setCursor(98, 5); display.print("z"); }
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
  pinMode(I2S_SPK_SD, OUTPUT);
  digitalWrite(I2S_SPK_SD, HIGH); // Endstufe dauerhaft aktiv (verhindert SD-Umschaltplopp)

  pinMode(BOOT_BUTTON_PIN, INPUT_PULLUP);
  pinMode(FIRE_BUTTON_PIN, INPUT_PULLUP);
  pinMode(POST_BUTTON_PIN, INPUT_PULLUP);
  initSnow();

  FastLED.addLeds<WS2812B, LED_DATA, GRB>(leds, NUM_LEDS);
  FastLED.addLeds<WS2812B, POST_LED_DATA, GRB>(postLeds, NUM_POST_LEDS);
  FastLED.setBrightness(MAX_LED_BRIGHTNESS);
  FastLED.setMaxPowerInVoltsAndMilliamps(5, 400);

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
  Serial.println("ESP32 IP-Adresse: " + WiFi.localIP().toString());

  server.on("/alarm", []() {
    hasPendingAlarm = true;
    alarmPlayCount = 0;
    lastAlarmSoundTime = 0;
    server.send(200, "text/plain", "Wichtelpost-Alarm aktiviert!");
  });
  server.begin();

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

void playServerAudio(String endpoint, bool withMouthAnimation) {
  String audioUrl = String(serverUrl);
  audioUrl.replace("/talk", endpoint);

  WiFiClient client;
  HTTPClient http;
  http.setTimeout(10000);

  if (http.begin(client, audioUrl)) {
    int httpCode = http.GET();
    if (httpCode == 200) {
      if (withMouthAnimation) {
        drawTomteEyes(4, 0, 0, 0, -12, false);
        setTargetColor(FIRE_COLOR_HIGH);
        for (int i = 0; i < 10; i++) { updateSmoothLeds(35); delay(10); }
      }

      http.setTimeout(1500);
      client.setTimeout(1500);

      i2sMic.end();
      delay(20);
      i2sSpk.setPins(I2S_SPK_BCLK, I2S_SPK_LRC, I2S_SPK_DIN, -1);
      i2sSpk.begin(I2S_MODE_STD, 24000, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO);

      uint8_t silence[480] = {0};
      for (int i = 0; i < 6; i++) i2sSpk.write(silence, sizeof(silence));

      int totalLenAudio = http.getSize();
      WiFiClient* stream = http.getStreamPtr();
      unsigned long startWait = millis();
      while (stream->available() < 1024 && millis() - startWait < 1000) delay(5);

      uint8_t wavHeader[44];
      int headerRead = 0;
      unsigned long headerStart = millis();
      while (headerRead < 44 && (millis() - headerStart < 1000)) {
        if (stream->available()) {
          headerRead += stream->readBytes(wavHeader + headerRead, 44 - headerRead);
        } else {
          delay(1);
        }
      }

      int bytesPlayed = 44;
      uint8_t buf[1024];
      unsigned long lastData = millis();
      float smoothLevel = 30.0;
      int fadeSamples = 0;
      const int FADE_TOTAL = 240;

      while ((totalLenAudio < 0 || bytesPlayed < totalLenAudio) && (millis() - lastData < 1200)) {
        if (stream->available()) {
          size_t n = stream->readBytes(buf, sizeof(buf));
          if (n > 0) {
            int16_t* samples = (int16_t*)buf;
            int sampleCount = n / 2;

            for (int s = 0; s < sampleCount && fadeSamples < FADE_TOTAL; s++, fadeSamples++) {
              samples[s] = (int16_t)((samples[s] * fadeSamples) / FADE_TOTAL);
            }

            i2sSpk.write(buf, n);
            bytesPlayed += n;
            lastData = millis();

            if (withMouthAnimation) {
              float rawLevel = constrain(abs(samples[0]) / 60.0, 25.0, 255.0);
              smoothLevel = (smoothLevel * 0.75) + (rawLevel * 0.25);
              CRGB talkColor = blend(FIRE_COLOR_LOW, FIRE_COLOR_HIGH, (uint8_t)smoothLevel);
              setTargetColor(talkColor);
            }
            updateSmoothLeds(45);
          }
        } else if (!http.connected()) {
          break;
        } else {
          delay(2);
        }
      }

      for (int i = 0; i < 4; i++) i2sSpk.write(silence, sizeof(silence));
      i2sSpk.end();
      delay(20);
      startMic();
    }
    http.end();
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

        setTargetColor(FIRE_COLOR_HIGH);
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

        uint8_t silence[480] = {0};
        for (int i = 0; i < 6; i++) i2sSpk.write(silence, sizeof(silence));

        int totalLenAudio = http.getSize();
        WiFiClient* stream = http.getStreamPtr();

        unsigned long startWait = millis();
        while (stream->available() < 1024 && millis() - startWait < 1000) {
          delay(5);
        }

        uint8_t wavHeader[44];
        int headerRead = 0;
        unsigned long headerStart = millis();
        while (headerRead < 44 && (millis() - headerStart < 1000)) {
          if (stream->available()) {
            headerRead += stream->readBytes(wavHeader + headerRead, 44 - headerRead);
          } else {
            delay(1);
          }
        }

        int bytesPlayed = 44;
        uint8_t buf[1024];
        unsigned long lastData = millis();
        float smoothLevel = 30.0;
        int fadeSamples = 0;
        const int FADE_TOTAL = 240;

        while ((totalLenAudio < 0 || bytesPlayed < totalLenAudio) && (millis() - lastData < 1200)) {
          if (stream->available()) {
            size_t n = stream->readBytes(buf, sizeof(buf));
            if (n > 0) {
              int16_t* samples = (int16_t*)buf;
              int sampleCount = n / 2;

              for (int s = 0; s < sampleCount && fadeSamples < FADE_TOTAL; s++, fadeSamples++) {
                samples[s] = (int16_t)((samples[s] * fadeSamples) / FADE_TOTAL);
              }

              i2sSpk.write(buf, n);
              bytesPlayed += n;
              lastData = millis();

              float rawLevel = constrain(abs(samples[0]) / 60.0, 25.0, 255.0);
              smoothLevel = (smoothLevel * 0.75) + (rawLevel * 0.25);

              CRGB talkColor = blend(FIRE_COLOR_LOW, FIRE_COLOR_HIGH, (uint8_t)smoothLevel);
              setTargetColor(talkColor);
              updateSmoothLeds(45);
            }
          } else if (!http.connected()) {
            break;
          } else {
            delay(2);
          }
        }

        for (int i = 0; i < 4; i++) i2sSpk.write(silence, sizeof(silence));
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
void loop() {
  server.handleClient();

  if (hasPendingAlarm && isPostPressed()) {
    delay(40);
    if (isPostPressed()) {
      hasPendingAlarm = false;
      alarmPlayCount = 0;
      if (isSleeping) wakeUpTomte();
      lastActivityTime = millis();
      updateSmoothLeds(40);
      playServerAudio("/alarm_text", true);
      while (isPostPressed()) delay(20);
      lastActivityTime = millis();
      return;
    }
  }

  if (hasPendingAlarm && alarmPlayCount < 5) {
    if (alarmPlayCount == 0 || (millis() - lastAlarmSoundTime >= 120000UL)) {
      if (isSleeping) wakeUpTomte();
      lastActivityTime = millis();
      alarmPlayCount++;
      lastAlarmSoundTime = millis();
      updateSmoothLeds(40);
      playServerAudio("/alarm_ton", false);
    }
  }

  if (isSleeping && isFirePressed()) {
    wakeUpTomte();
  }

  if (isSleeping) {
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
    return;
  }

  if (AUTO_SLEEP_MINUTES > 0 && (millis() - lastActivityTime > (unsigned long)AUTO_SLEEP_MINUTES * 60000UL)) {
    goToSleepTomte();
    return;
  }

  // --- LEBENDIGES LAGERFEUER-FLACKERN (schnelles, kontrastreiches Rot-Gelb-Spiel) ---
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

  if (isFirePressed() && audioBuffer != NULL) {
    lastActivityTime = millis();

    setTargetColor(CRGB::Green);
    drawTomteEyes(2, 0, -2, 0, -12, false);

    int recordedBytes = 0;
    while (isFirePressed() && recordedBytes < bufferSize) {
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
