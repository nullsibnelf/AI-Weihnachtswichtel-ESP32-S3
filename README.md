# 📌 Pin-Belegung (ESP32-S3 N16R8 – 3D-Druck-Redesign)

Diese Übersicht zeigt alle aktuell angeschlossenen Komponenten für das 3D-gedruckte Wichtel-Diorama (**Lagerfeuer**, **Sprossenfenster** und **Wichtel-Briefkasten**) auf Basis des **ESP32-S3-DevKitC-1 (N16R8)**.

## 🔌 Übersichtstabelle

| Bauteil | Pin am Bauteil | Pin am ESP32-S3 | Funktion / Hinweis |
| :--- | :--- | :--- | :--- |
| **INMP441** *(Mikrofon)* | `WS` | **`GPIO 4`** | Wort-Takt (Left/Right Clock) |
| | `SCK` | **`GPIO 5`** | Bit-Takt (Serial Clock) |
| | `SD` | **`GPIO 6`** | Audio-Daten vom Mikrofon |
| | `L/R` | **`GND`** | Wählt den linken Kanal (zwingend erforderlich!) |
| | `VDD` / `GND` | **`3.3V`** / **`GND`** | Stromversorgung (nur 3,3 V!) |
| **MAX98357A** *(Verstärker)* | `LRC` | **`GPIO 7`** | Left/Right Clock |
| | `BCLK` | **`GPIO 15`** | Bit-Takt |
| | `DIN` | **`GPIO 16`** | Audio-Daten zum Lautsprecher |
| | `VIN` / `GND` | **`5V`** / **`GND`** | Stromversorgung (läuft über geschlossene `IN-OUT`-Brücke) |
| **OLED Display** *(0,96" I2C)* | `SDA` | **`GPIO 8`** | I2C-Datenleitung (400 kHz) |
| | `SCL` | **`GPIO 9`** | I2C-Taktleitung |
| | `VCC` / `GND` | **`3.3V`** / **`GND`** | Stromversorgung (I2C-Adresse `0x3C`) |
| **12x NeoPixels** *(Lagerfeuer)* | `DIN` *(Daten)* | **`GPIO 10`** | Datenleitung für das transparente Lagerfeuer |
| | `+5V` / `GND` | **`5V`** / **`GND`** | Stromversorgung (läuft über geschlossene `IN-OUT`-Brücke) |
| **2x NeoPixels** *(Briefkasten)* | `DIN` *(Daten)* | **`GPIO 11`** | Datenleitung für die 2 Briefkasten-LEDs (in Reihe geschaltet) |
| | `+5V` / `GND` | **`5V`** / **`GND`** | Stromversorgung (gesamt mit Lagerfeuer auf max. 400 mA begrenzt) |
| **BOOT-Knopf** *(onboard)* | *(eingebaut)* | **`GPIO 0`** | Parallel zum Lagerfeuer-Taster (zum Debuggen) |
| **Lagerfeuer-Taster** *(Sprechen)* | Pol 1 / Pol 2 | **`GPIO 12`** ↔ **`GND`** | Zuhören, solange gedrückt (`INPUT_PULLUP`) |
| **Briefkasten-Taster** *(Termin)* | Pol 1 / Pol 2 | **`GPIO 13`** ↔ **`GND`** | Liest wartende Termin-Ansage vor (`INPUT_PULLUP`) |

## ⚠️ Wichtige Hinweise zur Verkabelung
* **Stromversorgung:** Das System ist für Dauerstrom über ein 5V-USB-Netzteil am ESP32-S3 ausgelegt (der manuelle Schlaf-Taster wurde entfernt; der automatische Schlafmodus nach 5 Minuten Inaktivität bleibt aktiv).
* **Gemeinsame Masse (`GND`):** Alle Bauteile müssen miteinander verbundenes `GND` haben.
* **Lötbrücke `IN-OUT`:** Auf der Oberseite des ESP32-S3-Boards neben der USB-Buchse muss das `IN-OUT`-Pad mit Lötzinn gebrückt sein, damit am `5V`-Pin die 5 Volt für Verstärker und alle 14 NeoPixels anliegen.
* **Taster ohne Vorwiderstand:** Beide externen Taster (`GPIO 12` und `GPIO 13`) nutzen die internen Pull-Up-Widerstände (`INPUT_PULLUP`) des ESP32 und schalten direkt gegen **`GND`**.

