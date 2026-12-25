# 🛠️ Stückliste (BOM) & Verkabelung

## 📦 Benötigte Bauteile

| Menge | Bauteil | Spezifikation / Hinweis |
| :--- | :--- | :--- |
| 1x | **ESP32-S3 N16R8** | DevKit mit 16 MB Flash & 8 MB OPI PSRAM |
| 1x | **INMP441** | Omnidirektionales I2S-MEMS-Mikrofon |
| 1x | **MAX98357A** | I2S Class-D Mono-Audioverstärker (3 W) |
| 1x | **Mini-Lautsprecher** | 4 Ω / 3 W (passend zum 3D-Druck-Gehäuse) |
| 1x | **0,96" OLED Display** | I2C-Schnittstelle, 128×64 Pixel, SSD1306 (Adresse `0x3C`) |
| 12x | **WS2812B LEDs** | Adressierbare RGB-LEDs (Ring oder Streifen) für das Lagerfeuer |
| 2x | **WS2812B LEDs** | Adressierbare RGB-LEDs (in Reihe) für den Briefkasten |
| 2x | **Mikrotaster** | Schließer (unter dem transparenten Lagerfeuer & im Briefkasten) |
| 1x | **Elko 47 µF (≥ 6,3 V)** | Stützkondensator direkt an `VIN` & `GND` des MAX98357A gegen Spannungseinbrüche |
| 1x | **5V USB-Netzteil** | Mindestens 2 A Ausgangsstrom + USB-C-Kabel |
| – | **3D-Druck-Gehäuse** | Druckdateien aus `Hardware/3D-Druck/3MF/` bzw. `STL/` |

---

## ⚠️ Wichtiger Hinweis vor dem Löten (`IN-OUT`-Lötbrücke)

Auf vielen **ESP32-S3 N16R8** Boards ist der **`5V`-Pin** ab Werk nicht direkt mit der USB-Stromversorgung verbunden.
* Suche auf der Ober- oder Unterseite direkt neben der USB-C-Buchse das kleine zweigeteilte Lötpad **`IN-OUT`** (manchmal auch `VBUS` / `5V`).
* Verbinde beide Hälften mit einem kleinen Tropfen Lötzinn, damit am `5V`-Pin die vollen 5 V für Verstärker und LEDs anliegen.

---

## 📌 Vollständiger Schaltplan (ESP32-S3 N16R8)

### 1. Mikrofon (`INMP441`)
* `VDD` → **`3.3V`**
* `GND` → **`GND`**
* `L/R` → **`GND`** *(wichtig: legt das Mikrofon auf den linken I2S-Kanal fest)*
* `WS` → **`GPIO 4`**
* `SCK` → **`GPIO 5`**
* `SD` → **`GPIO 6`**

### 2. Verstärker (`MAX98357A`) & Lautsprecher
* `VIN` → **`5V`** *(47 µF Elko direkt zwischen `VIN` (+) und `GND` (-) löten)*
* `GND` → **`GND`**
* `LRC` → **`GPIO 7`**
* `BCLK` → **`GPIO 15`**
* `DIN` → **`GPIO 16`**
* `SD` → **`GPIO 17`** *(wird im Sketch dauerhaft auf `HIGH` gehalten, um Umschalt-Plopps zu vermeiden)*
* `GAIN` → *unbeschaltet lassen* (`9 dB` Standardverstärkung)
* Lautsprecher `+` / `-` → Schraubklemme / Lötpads am MAX98357A

### 3. OLED Display (`0,96" I2C`)
* `VCC` → **`3.3V`**
* `GND` → **`GND`**
* `SDA` → **`GPIO 8`**
* `SCL` → **`GPIO 9`**

### 4. LEDs (`WS2812B`)
* **Lagerfeuer (12 LEDs):** `+5V` → **`5V`**, `GND` → **`GND`**, `DIN` → **`GPIO 10`**
* **Briefkasten (2 LEDs in Reihe):** `+5V` → **`5V`**, `GND` → **`GND`**, `DIN` → **`GPIO 11`**

### 5. Taster (schalten gegen `GND`, nutzen internen Pull-Up)
* **Lagerfeuer-Taste (Sprechen):** Pol 1 → **`GPIO 12`**, Pol 2 → **`GND`** *(parallel zum onboard `BOOT`-Taster)*
* **Briefkasten-Taste (Post abhören):** Pol 1 → **`GPIO 13`**, Pol 2 → **`GND`**

---

## 🔧 Einbau-Tipps für das 3D-Druck-Gehäuse
* **Schallöffnung am INMP441:** Achte darauf, dass die kleine runde Sensoröffnung auf dem Mikrofon-Chip frei nach außen Richtung Wichteltür/Gitter zeigt und nicht mit Heißkleber verschlossen wird.
* **Kabelzugentlastung:** Feine Litzen an den Sensor-Pins mit einem kleinen Punkt Heißkleber sichern, damit beim Schließen des Gehäuses keine Lötstelle abreißt.
