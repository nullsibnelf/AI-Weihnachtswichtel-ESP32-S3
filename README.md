# 🎅 Tomte – KI-Weihnachtswichtel (ESP32-S3 & ioBroker)

Interaktiver Weihnachtswichtel im 3D-Druck-Gehäuse mit Lagerfeuer-Sprechtaste, OLED-Sprossenfenster und Briefkasten-Alarm.

## ✨ Funktionen (3D-Druck-Redesign)
* **Sprossenfenster (OLED):** Animierte Augen, Positionswechsel, Schneeflocken und automatischer Schlafmodus nach 5 Minuten (`zZz`).
* **Lagerfeuer-Taste (12x WS2812B):** Kaminfeuer im Ruhezustand; Drücken startet die Sprachaufnahme (Grün -> Lila -> Gold, max. 400 mA).
* **Briefkasten-Alarm (2x WS2812B):** Zeitplan-Erinnerungen läuten per MP3-Glocke (bis zu 5x alle 2 Min.) und lassen die Briefkasten-LEDs regenbogenfarben pulsieren, bis die Briefkasten-Taste gedrückt wird.
* **ioBroker & Node-RED:** Steuerung über `0_userdata.0.Tomte` (`Groq_Key`, `Charakter`, `Auftrag`, `Zeitplan`), Gesprächsgedächtnis und Smart-Home-Befehle.

## 📂 Ordnerstruktur
* `Arduino/Tomte_ESP32S3.ino` – Finaler ESP32-S3 Code
* `hardware/Pinbelegung.md` & `hardware/BOM_und_Verkabelung.md` – Anschlüsse & Stückliste
* `IO_broker/Anleitung_ioBroker.md` & `IO_broker/node-red-flow.json` – Backend-Setup & Flow

## 📌 Kurz-Pinout (ESP32-S3 N16R8)
* **Mikrofon (INMP441):** `WS` GPIO 4, `SCK` GPIO 5, `SD` GPIO 6, `L/R` GND, `VDD` 3.3V
* **Verstärker (MAX98357A):** `LRC` GPIO 7, `BCLK` GPIO 15, `DIN` GPIO 16, `VIN` 5V
* **OLED 0.96":** `SDA` GPIO 8, `SCL` GPIO 9, `VCC` 3.3V
* **LEDs:** 12x Lagerfeuer an `GPIO 10`, 2x Briefkasten an `GPIO 11` (`+5V` an 5V)
* **Taster (gegen GND):** Lagerfeuer-Taste `GPIO 12` (parallel `BOOT` `GPIO 0`), Briefkasten-Taste `GPIO 13`
# 🎅 Tomte – Interaktiver KI-Weihnachtswichtel mit Smart-Home-Zauber

**Tomte** ist ein sprechender Weihnachtswichtel auf Basis eines **ESP32-S3** und **ioBroker / Node-RED**. Hinter einem kleinen OLED-Sprossenfenster schaut Tomte neugierig ins Kinderzimmer, führt kindgerechte Gespräche mit Gedächtnis und kann sogar Smart-Home-Geräte (wie den Rollladen) „verzaubern“.

## ✨ Funktionen (Endstand)
* **Animiertes Sprossenfenster (OLED):** Tomte blinzelt, wechselt die Fensterplätze, während draußen Schneeflocken vorbeirieseln.
* **Schlafmodus (`zZz`):** Per Taster oder automatisch nach 5 Minuten Inaktivität schläft Tomte ein (10 Sek. Schnarch-Animation, danach Display & LEDs komplett aus).
* **12x NeoPixel-Ambiente:** Sanftes Kaminfeuer-Glimmen im Ruhezustand, grünes Leuchten beim Zuhören, lila beim Nachdenken und weiches Pulsieren beim Sprechen (strombegrenzt auf 350 mA).
* **ioBroker-Steuerung:** API-Key, Wichtel-Charakter (inkl. `//`-Kommentaren) und tägliche Aufträge (z. B. Zähneputzen) werden bequem über Datenpunkte unter `0_userdata.0.Tomte` gepflegt.
* **Gesprächsgedächtnis & Smart-Home:** Merkt sich die letzten 6 Nachrichten und steuert per geheimem Zauberwort (`[ROLLO_HOCH]`, `[LICHT_AN]`, etc.) ioBroker-Geräte.

## 📂 Repository-Struktur
* `hardware/BOM_und_Verkabelung.md` – Stückliste, Lötbrücken & LiPo-Schaltplan
* `firmware/Tomte_ESP32S3.ino` – Arduino-Sketch für den ESP32-S3
* `iobroker/Anleitung_ioBroker.md` – Komplette Schritt-für-Schritt-Einrichtung
* `iobroker/node-red-flow.json` – Fertiger Node-RED Flow inkl. SmartHome & Gedächtnis

## 📌 Pin-Belegung (ESP32-S3 N16R8)

| Bauteil | Pin am Bauteil | ESP32-S3 Pin | Hinweis |
| :--- | :--- | :--- | :--- |
| **INMP441** (Mikrofon) | `WS` / `SCK` / `SD` | `GPIO 4` / `5` / `6` | `L/R` auf `GND`, `VDD` auf `3.3V` |
| **MAX98357A** (Verstärker) | `LRC` / `BCLK` / `DIN` | `GPIO 7` / `15` / `16` | `VIN` auf `5V` |
| **OLED 0.96"** (I2C) | `SDA` / `SCL` | `GPIO 8` / `9` | `VCC` auf `3.3V`, Adresse `0x3C` |
| **12x WS2812B** (NeoPixel) | `DIN` | `GPIO 10` | `+5V` auf `5V` |
| **Tür-Taster / Reed** | Pol 1 / Pol 2 | `GPIO 12` ↔ `GND` | Parallel zum `BOOT`-Taster (`GPIO 0`) |
| **Schlaf-/Wach-Taster** | Pol 1 / Pol 2 | `GPIO 13` ↔ `GND` | Schaltet Schlafmodus an/aus |
