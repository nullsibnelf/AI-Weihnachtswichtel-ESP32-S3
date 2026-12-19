# 🎅 Tomte – Interaktiver KI-Weihnachtswichtel mit Smart-Home-Zauber

**Ein lebendiger Weihnachtswichtel für das Kinderzimmer – mit flackerndem Lagerfeuer, verschneitem Sprossenfenster, geheimer Wichtelpost und echter Smart-Home-Magie!**

Hinter einer kleinen Wichteltür wohnt **Tomte** auf Basis eines **ESP32-S3** und **ioBroker / Node-RED**. Drückt man auf das transparente Lagerfeuer, hört Tomte zu, merkt sich das Gespräch, antwortet mit kindgerechter Stimme und kann auf Wunsch sogar Rollläden, Lichter oder Hörspiele im Kinderzimmer „verzaubern“.

 <img src="media/PXL_20261219_065657787.jpg" width="560" alt="Testaufbau"> 
 
---

## ✨ Was Tomte alles kann

* 🔥 **Interaktives Lagerfeuer als Sprechtaste (12x WS2812B):** Im Ruhezustand glimmt ein gemütliches Kaminfeuer. Ein Druck auf das Lagerfeuer startet die Aufnahme – die LEDs zeigen den Status von *Zuhören* (Grün) über *Nachdenken* (Lila) bis hin zum sanften *Pulsieren beim Sprechen* (Gold, strombegrenzt auf 400 mA).
* 🪟 **Lebendiges Sprossenfenster (0,96" OLED):** Tomte blinzelt, schaut neugierig durch verschiedene Scheiben ins Zimmer, während draußen Schneeflocken vorbeirieseln. Nach 5 Minuten Ruhe schläft er mit einer kleinen `zZz`-Animation ein, bevor Display und Feuer komplett ausgehen.


| Tomte im Sprossenfenster | Tomte im Schlafmodus (`zZz`) |
| :---: | :---: |
| <img src="media/watching.gif" height="240" alt="Tomte wach"> | <img src="media/sleeping.gif" height="240" alt="Tomte schläft"> |


* 📬 **Wichtel-Briefkasten mit Termin-Alarm (2x WS2812B):** Über einen eigenen Zeitplan im ioBroker läutet Tomte per MP3-Glocke (bis zu 5-mal alle 2 Minuten) und lässt den Briefkasten regenbogenfarben pulsieren – bis die Briefkasten-Taste gedrückt wird und er seine Nachricht vorliest.
* 🪄 **Smart-Home-Zauber & Gedächtnis (ioBroker & Node-RED):** Tomte merkt sich die letzten 6 Nachrichten und schaltet per geheimem Zauberwort (`[ROLLO_HOCH]`, `[LICHT_AN]`, `[MUSIK_AN]`) Geräte im ioBroker.
* ⚙️ **Komfortable Eltern-Steuerung:** Charakter, API-Key, spontane Tagesaufträge (z. B. *Zähneputzen* oder *Hausaufgaben*) und feste Erinnerungszeiten lassen sich jederzeit bequem unter `0_userdata.0.Tomte` anpassen – ganz ohne den ESP32 neu zu flashen.

---

## 📂 Aufbau des Repositorys

* `Arduino/Tomte_ESP32S3.ino` – Kompletter Arduino-Sketch für das 3D-Druck-Diorama
* `hardware/BOM_und_Verkabelung.md` – Stückliste (Sourcing), Lötbrücken-Hinweis & Schaltplan
* `IO_broker/Anleitung_ioBroker.md` – Schritt-für-Schritt-Einrichtung für Raspberry Pi, ioBroker & Node-RED
* `IO_broker/node-red-flow.json` – Fertiger Node-RED-Flow inkl. Sprachverarbeitung, Smart-Home & Zeitplan-Wecker
* `Feature_Aufgabensteuerung.md` – Tipps für den Alltag & automatisches Zurücksetzen von Aufgaben
* `optionale_Features.md` – Charakter-Vorlage & alternative Auslöser (Ultraschall, Spracherkennung, Touch)

---

## 📌 Pin-Belegung (ESP32-S3 N16R8)

| Bauteil | Pin am Bauteil | ESP32-S3 Pin | Funktion / Hinweis |
| :--- | :--- | :--- | :--- |
| **INMP441** *(Mikrofon)* | `WS` / `SCK` / `SD` | **`GPIO 4`** / **`5`** / **`6`** | `L/R` auf `GND`, `VDD` auf `3.3V` |
| **MAX98357A** *(Verstärker)* | `LRC` / `BCLK` / `DIN` | **`GPIO 7`** / **`15`** / **`16`** | `VIN` auf `5V` (über `IN-OUT`-Brücke) |
| **OLED 0,96"** *(I2C)* | `SDA` / `SCL` | **`GPIO 8`** / **`9`** | `VCC` auf `3.3V`, Adresse `0x3C` |
| **12x WS2812B** *(Lagerfeuer)* | `DIN` | **`GPIO 10`** | `+5V` auf `5V` |
| **2x WS2812B** *(Briefkasten)* | `DIN` | **`GPIO 11`** | In Reihe geschaltet (`+5V` auf `5V`) |
| **Lagerfeuer-Taste** *(Sprechen)* | Pol 1 / Pol 2 | **`GPIO 12`** ↔ **`GND`** | Parallel zum onboard `BOOT`-Taster (`GPIO 0`) |
| **Briefkasten-Taste** *(Termin)* | Pol 1 / Pol 2 | **`GPIO 13`** ↔ **`GND`** | Spielt wartende Wichtelpost ab (`INPUT_PULLUP`) |

---

## 🚀 Schnellstart in 3 Schritten

1. **Hardware verdrahten:** Alle Bauteile nach der Pin-Tabelle anschließen und auf dem ESP32-S3 das Lötpad `IN-OUT` neben der USB-Buchse brücken, damit am `5V`-Pin die Versorgungsspannung für Verstärker und LEDs anliegt.
2. **Backend einrichten:** Auf dem Raspberry Pi `ffmpeg` und `edge-tts` installieren, die Datenpunkte unter `0_userdata.0.Tomte` anlegen und den Flow aus `IO_broker/node-red-flow.json` in Node-RED importieren (Details in `IO_broker/Anleitung_ioBroker.md`).
3. **Firmware flashen:** In `Arduino/Tomte_ESP32S3.ino` WLAN-Daten und ioBroker-IP eintragen, in der Arduino IDE **`OPI PSRAM`** aktivieren und hochladen.

---

*Viel Freude beim Nachbauen und eine magische Advents- und Weihnachtszeit!* 🎄
