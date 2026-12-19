# 📌 Pin-Belegung (ESP32-S3 N16R8 – 3D-Druck-Redesign)

## 🔌 Übersichtstabelle

| Bauteil | Pin | ESP32-S3 | Hinweis |
| :--- | :--- | :--- | :--- |
| **INMP441** *(Mikrofon)* | `WS` / `SCK` / `SD` | `GPIO 4` / `5` / `6` | `L/R` an `GND`, `VDD` an `3.3V` |
| **MAX98357A** *(Amp)* | `LRC` / `BCLK` / `DIN` | `GPIO 7` / `15` / `16` | `VIN` an `5V` (über `IN-OUT`-Brücke) |
| **OLED 0,96"** *(I2C)* | `SDA` / `SCL` | `GPIO 8` / `9` | `VCC` an `3.3V`, Adresse `0x3C` |
| **12x WS2812B** *(Feuer)* | `DIN` | `GPIO 10` | `+5V` an `5V` (Lagerfeuer) |
| **2x WS2812B** *(Post)* | `DIN` | `GPIO 11` | In Reihe geschaltet (`+5V` an `5V`) |
| **BOOT-Knopf** | *(onboard)* | `GPIO 0` | Parallel zum Lagerfeuer-Taster |
| **Lagerfeuer-Taster** | Pol 1 / Pol 2 | `GPIO 12` ↔ `GND` | Sprechtaste (`INPUT_PULLUP`) |
| **Briefkasten-Taster** | Pol 1 / Pol 2 | `GPIO 13` ↔ `GND` | Spielt Termin-Ansage ab (`INPUT_PULLUP`) |

## ⚠️ Hinweise zur Verkabelung
* **Stromversorgung:** Dauerstrom über 5V-USB-Netzteil (Auto-Sleep nach 5 Min. aktiv, kein Schlaf-Taster).
* **Lötbrücke `IN-OUT`:** Neben der USB-Buchse brücken, damit `5V` an Verstärker & LEDs anliegt (max. 400 mA).
* **Gemeinsame Masse:** Alle `GND`-Leitungen miteinander verbinden; Taster schalten direkt gegen `GND`.
