#include <WiFi.h>
#include <HTTPClient.h>
#include <WebServer.h>
#include <Wire.h>
#include <ESP_I2S.h>
#include <FastLED.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ArduinoOTA.h>
#include "config.h"

// Globale Hardware-Objekte
CRGB leds[NUM_LEDS];
CRGB targetLeds[NUM_LEDS];
CRGB postLeds[NUM_POST_LEDS];

Adafruit_SSD1306 display(128, 64, &Wire, -1);
I2SClass i2sMic;
I2SClass i2sSpk;
WebServer server(80);

// Audio-Puffer
const int sampleRate       = 16000;
const int maxRecordSeconds = 8;
const int bufferSize       = sampleRate * maxRecordSeconds * 2;
uint8_t* audioBuffer;

// Zustands-Variablen
bool isSleeping         = false;
bool displayIsOff       = false;
bool isOtaUpdating      = false;
unsigned long sleepStartTime   = 0;
unsigned long lastActivityTime = 0;

bool hasPendingAlarm             = false;
int alarmPlayCount               = 0;
unsigned long lastAlarmSoundTime = 0;

bool isFirePressed() {
  return (digitalRead(BOOT_BUTTON_PIN) == LOW || digitalRead(FIRE_BUTTON_PIN) == LOW);
}

bool isPostPressed() {
  return (digitalRead(POST_BUTTON_PIN) == LOW);
}

// Funktions-Vorankündigungen für die anderen Tabs
void initSnow();
void updateSmoothLeds(uint8_t blendSpeed = 25);
void drawTomteEyes(int mode, int lookX = 0, int lookY = 0, int posX = 0, int posY = 0, bool withSnow = true);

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

  // Over-The-Air (OTA) WLAN-Updates einrichten
  ArduinoOTA.setHostname(otaHostname);
  ArduinoOTA.setPassword(otaPassword);
  ArduinoOTA.onStart([]() {
    isOtaUpdating = true;
    FastLED.clear(true);
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(22, 28);
    display.print("Update laeuft...");
    display.display();
  });
  ArduinoOTA.begin();

  startMic();
  lastActivityTime = millis();
  drawTomteEyes(0, 0, 0, 0, -12, true);
}

void loop() {
  ArduinoOTA.handle();
  if (isOtaUpdating) return;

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

  if (isSleeping && isFirePressed()) wakeUpTomte();

  if (isSleeping) {
    handleSleepAnimation();
    return;
  }

  if (AUTO_SLEEP_MINUTES > 0 && (millis() - lastActivityTime > (unsigned long)AUTO_SLEEP_MINUTES * 60000UL)) {
    goToSleepTomte();
    return;
  }

  updateIdleAnimations();

  if (isFirePressed() && audioBuffer != NULL) {
    handleVoiceRecording();
  }
}
