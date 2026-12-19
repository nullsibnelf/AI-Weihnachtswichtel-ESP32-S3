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
