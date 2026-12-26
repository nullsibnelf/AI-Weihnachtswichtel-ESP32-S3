#include <WiFi.h>
#include <HTTPClient.h>
#include <WebServer.h>
#include <ArduinoOTA.h>
#include <ESP_I2S.h>
#include <FastLED.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "config.h"

I2SClass i2sMic;
I2SClass i2sSpk;
WebServer server(80);
Adafruit_SSD1306 display(128, 64, &Wire, -1);

CRGB leds[NUM_LEDS];
CRGB targetLeds[NUM_LEDS];
CRGB postLeds[NUM_POST_LEDS];

const int sampleRate = 16000;
const int maxRecordSeconds = 12;
const int bufferSize = sampleRate * 2 * maxRecordSeconds;
uint8_t* audioBuffer = nullptr;

bool hasPendingAlarm = false;
int alarmPlayCount = 0;
unsigned long lastAlarmSoundTime = 0;
unsigned long lastActivityTime = 0;
unsigned long sleepStartTime = 0;
bool isSleeping = false;
bool displayIsOff = false;

bool isFirePressed() {
  return (digitalRead(FIRE_BUTTON_PIN) == LOW) || (digitalRead(BOOT_BUTTON_PIN) == LOW);
}

bool isPostPressed() {
  return (digitalRead(POST_BUTTON_PIN) == LOW);
}

void handleAlarmTrigger() {
  hasPendingAlarm = true;
  alarmPlayCount = 1;
  lastAlarmSoundTime = millis();
  server.send(200, "text/plain", "OK");
  if (isSleeping) wakeUpTomte();
  playServerAudio("/alarm_ton", false);
}

void setup() {
  Serial.begin(115200);

  pinMode(BOOT_BUTTON_PIN, INPUT_PULLUP);
  pinMode(FIRE_BUTTON_PIN, INPUT_PULLUP);
  pinMode(POST_BUTTON_PIN, INPUT_PULLUP);

  pinMode(I2S_SPK_SD, OUTPUT);
  digitalWrite(I2S_SPK_SD, HIGH);

  Wire.begin(OLED_SDA, OLED_SCL);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.display();

  FastLED.addLeds<WS2812B, LED_DATA, GRB>(leds, NUM_LEDS);
  FastLED.addLeds<WS2812B, POST_LED_DATA, GRB>(postLeds, NUM_POST_LEDS);
  FastLED.setBrightness(MAX_LED_BRIGHTNESS);
  fill_solid(leds, NUM_LEDS, CRGB::Blue);
  fill_solid(targetLeds, NUM_LEDS, CRGB::Blue);
  fill_solid(postLeds, NUM_POST_LEDS, CRGB::Black);
  FastLED.show();

  audioBuffer = (uint8_t*)ps_malloc(bufferSize + 44);
  if (!audioBuffer) audioBuffer = (uint8_t*)malloc(bufferSize + 44);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
  }

  server.on("/alarm", HTTP_GET, handleAlarmTrigger);
  server.begin();

  ArduinoOTA.setHostname(otaHostname);
  ArduinoOTA.setPassword(otaPassword);
  ArduinoOTA.begin();

  initSnow();
  startMic();
  lastActivityTime = millis();
  drawTomteEyes(0, 0, 0, 0, -12, true);
}

void loop() {
  ArduinoOTA.handle();
  server.handleClient();

  if (hasPendingAlarm && isPostPressed()) {
    delay(40);
    if (isPostPressed()) {
      hasPendingAlarm = false;
      alarmPlayCount = 0;
      if (isSleeping) wakeUpTomte();
      lastActivityTime = millis();
      updateSmoothLeds(40);

      // Warten, bis der Briefkasten-Taster komplett losgelassen wurde + Entprellzeit
      while (isPostPressed()) {
        delay(10);
        yield();
      }
      delay(150);

      playServerAudio("/alarm_text", true);
      lastActivityTime = millis();
    }
  }

  if (hasPendingAlarm && alarmPlayCount < 3 && (millis() - lastAlarmSoundTime > 120000)) {
    lastAlarmSoundTime = millis();
    alarmPlayCount++;
    playServerAudio("/alarm_ton", false);
  }

  if (isFirePressed()) {
    delay(40);
    if (isFirePressed()) {
      if (isSleeping) wakeUpTomte();
      handleVoiceRecording();
    }
  }

  if (!isSleeping && (millis() - lastActivityTime > (unsigned long)AUTO_SLEEP_MINUTES * 60000UL)) {
    goToSleepTomte();
  }

  if (isSleeping) {
    handleSleepAnimation();
  } else {
    updateIdleAnimations();
  }

  delay(10);
}
