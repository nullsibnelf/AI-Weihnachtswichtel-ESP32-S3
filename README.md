
🎅 Tomte – Interaktiver KI-Weihnachtswichtel mit Smart-Home-Zauber

Tomte ist ein sprechender Weihnachtswichtel auf Basis eines ESP32-S3 und ioBroker / Node-RED. Eingebaut in ein 3D-gedrucktes Wichtel-Diorama (mit transparentem Lagerfeuer als Sprechtaste, Deko-Tür, verschneitem OLED-Sprossenfenster und einem eigenen Wichtel-Briefkasten) führt Tomte kindgerechte Gespräche mit Gedächtnis, spielt geplante Termin-Ansagen ab und kann sogar Smart-Home-Geräte „verzaubern“.

✨ Funktionen (Endstand – 3D-Druck-Redesign)

• Animiertes Sprossenfenster (OLED): Tomte blinzelt, wechselt die Fensterplätze, während draußen Schneeflocken vorbeirieseln.
• Lagerfeuer-Sprechtaste (12x WS2812B): Sanftes Kaminfeuer-Glimmen im Ruhezustand; durch Drücken auf das transparente Lagerfeuer hört Tomte zu (Grün), überlegt (Lila) und spricht (Gold, strombegrenzt auf 400 mA).
• Wichtel-Briefkasten & Zeitplan-Alarm (2x WS2812B): Geplante Erinnerungen (z. B. Aufstehen, Hausaufgaben, Zähneputzen) werden über einen ioBroker-Zeitplan ausgelöst. Tomte läutet per MP3-Glocke (bis zu 5x im 2-Minuten-Takt) und lässt die Briefkasten-LEDs regenbogenfarben pulsieren, bis die Briefkasten-Taste gedrückt wird.
• Automatischer Schlafmodus (zZz): Nach 5 Minuten Inaktivität schläft Tomte automatisch ein (10 Sek. Schnarch-Animation, danach Display & Lagerfeuer-LEDs aus; Briefkasten-LEDs bleiben bei wartender Post aktiv).
• ioBroker-Steuerung: API-Key, Wichtel-Charakter (inkl. //-Kommentaren), Tagesaufträge und Zeitplan werden bequem über Datenpunkte unter 0_userdata.0.Tomte gepflegt.
• Gesprächsgedächtnis & Smart-Home: Merkt sich die letzten 6 Nachrichten und steuert per geheimem Zauberwort ([ROLLO_HOCH], [LICHT_AN], etc.) ioBroker-Geräte.

📂 Repository-Struktur

• hardware/BOM_und_Verkabelung.md – Stückliste, Lötbrücken & Optional-Schaltplan
• hardware/Pinbelegung.md – Komplette Pin-Übersicht für den ESP32-S3
• Arduino/Tomte_ESP32S3.ino – Finaler Arduino-Sketch (Lagerfeuer, Fenster, Briefkasten-Alarm)
• IO_broker/Anleitung_ioBroker.md – Schritt-für-Schritt-Einrichtung (Raspberry Pi, ioBroker & Node-RED)
• IO_broker/node-red-flow.json – Fertiger Node-RED Flow inkl. SmartHome, Gedächtnis & Zeitplan
• Feature_Aufgabensteuerung.md – Anleitung für tägliche Aufgaben & Auto-Reset
• optionale_Features.md – Alternative Sensoren (Ultraschall, VAD, Touch) & Charakter-Vorlage

📌 Pin-Belegung (ESP32-S3 N16R8)


Bauteil	Pin am Bauteil	ESP32-S3 Pin	Hinweis
INMP441 (Mikrofon)	WS / SCK / SD	GPIO 4 / 5 / 6	L/R auf GND, VDD auf 3.3V
MAX98357A (Verstärker)	LRC / BCLK / DIN	GPIO 7 / 15 / 16	VIN auf 5V
OLED 0.96" (I2C)	SDA / SCL	GPIO 8 / 9	VCC auf 3.3V, Adresse 0x3C
12x WS2812B (Lagerfeuer)	DIN	GPIO 10	+5V auf 5V
2x WS2812B (Briefkasten)	DIN	GPIO 11	In Reihe geschaltet (+5V auf 5V)
Lagerfeuer-Sprechtaste	Pol 1 / Pol 2	GPIO 12 ↔ GND	Parallel zum BOOT-Taster (GPIO 0)
Briefkasten-Taster	Pol 1 / Pol 2	GPIO 13 ↔ GND	Liest wartende Termin-Ansage vor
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

