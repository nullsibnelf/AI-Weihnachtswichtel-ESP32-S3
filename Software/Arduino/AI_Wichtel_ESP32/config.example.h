#pragma once
#include <FastLED.h>

// ==========================================
// 1. WLAN, SERVER & OTA EINSTELLUNGEN
// ==========================================
const char* ssid        = "DEIN_WLAN_NAME";
const char* password    = "DEIN_WLAN_PASSWORT";
const char* serverUrl   = "http://DEINE_IOBROKER_IP:1880/talk";
const char* otaHostname = "Tomte-Wichtel";
const char* otaPassword = "tomte";

// ==========================================
// 2. LED-, SCHLAF- & LAGERFEUER-EINSTELLUNGEN
// ==========================================
#define NUM_LEDS           12
#define NUM_POST_LEDS      2
#define MAX_LED_BRIGHTNESS 35
#define AUTO_SLEEP_MINUTES 5

const CRGB FIRE_COLOR_LOW  = CRGB(255, 20, 0);   // Glut-Farbe (tiefes Rot)
const CRGB FIRE_COLOR_HIGH = CRGB(255, 175, 0);  // Flammen-Farbe (warmes Gelb-Orange)

// ==========================================
// 3. HARDWARE PIN-BELEGUNG (ESP32-S3 N16R8)
// ==========================================
// Mikrofon (INMP441)
#define I2S_MIC_WS      4
#define I2S_MIC_SCK     5
#define I2S_MIC_SD      6

// Verstärker (MAX98357A)
#define I2S_SPK_LRC     7
#define I2S_SPK_BCLK    15
#define I2S_SPK_DIN     16
#define I2S_SPK_SD      17   // Shutdown-Pin (SD) dauerhaft HIGH gegen Umschalt-Plopp

// OLED Display (0,96" I2C)
#define OLED_SDA        8
#define OLED_SCL        9

// NeoPixel LEDs (WS2812B)
#define LED_DATA        10
#define POST_LED_DATA   11

// Taster (gegen GND)
#define BOOT_BUTTON_PIN 0
#define FIRE_BUTTON_PIN 12
#define POST_BUTTON_PIN 13
