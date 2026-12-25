# 🎅 Tomte – Interaktiver KI-Weihnachtswichtel mit Smart-Home-Zauber

**Ein lebendiger Weihnachtswichtel für das Kinderzimmer – mit flackerndem Lagerfeuer, verschneitem Sprossenfenster, geheimer Wichtelpost, lernfähigem Gedächtnis, 3D-Druck-Gehäuse und echter Smart-Home-Magie!**

Hinter einer kleinen Wichteltür wohnt **Tomte** auf Basis eines **ESP32-S3** und **ioBroker / Node-RED**. Drückt man auf das transparente Lagerfeuer, hört Tomte zu, merkt sich das Gespräch, sucht bei aktuellen Fragen im Internet nach, lernt Vorlieben und Erlebnisse des Kindes dauerhaft dazu und antwortet mit kindgerechter Stimme.

<img src="media/PXL_20261219_065657787.jpg" width="560" alt="Testaufbau">
<img src="media/Wichtelhaus.png" width="560" alt="3D-Modell">

---

## ✨ Was Tomte alles kann

* 🔥 **Interaktives Lagerfeuer als Sprechtaste (12x WS2812B):** Im Ruhezustand flackert ein kontrastreiches Rot-Gelb-Kaminfeuer. Ein Druck auf das Lagerfeuer startet die Aufnahme – die LEDs zeigen den Status von *Zuhören* (Grün) über *Nachdenken* (Lila) bis hin zum sanften *Pulsieren beim Sprechen* (Gold, strombegrenzt auf 400 mA).
* 🪟 **Lebendiges Sprossenfenster (0,96" OLED):** Tomte blinzelt, schaut neugierig durch verschiedene Scheiben ins Zimmer, während draußen Schneeflocken vorbeirieseln. Nach 5 Minuten Ruhe schläft er mit einer kleinen `zZz`-Animation ein, bevor Display und Feuer komplett ausgehen.

| Tomte im Sprossenfenster | Tomte im Schlafmodus (`zZz`) |
| :---: | :---: |
| <img src="media/watching.gif" height="240" alt="Tomte wach"> | <img src="media/sleeping.gif" height="240" alt="Tomte schläft"> |

* 📬 **Wichtel-Briefkasten mit Termin-Alarm (2x WS2812B):** Über Wochen-Zeitplan, selbstlöschende Einmal-Termine oder spontane Smartphone-Sprachbefehle (`/google_post`, `/google_kalender`) läutet Tomte per MP3-Glocke (bis zu 5-mal alle 2 Minuten) und lässt den Briefkasten regenbogenfarben pulsieren – bis die Briefkasten-Taste gedrückt wird und er seine Nachricht vorliest.
* 🧠 **Kurzzeit- & Langzeit-Gedächtnis (`Wissen_ueber_Abby`):** Tomte merkt sich die letzten 6 Nachrichten im Gespräch und speichert wichtige neue Infos über das Kind automatisch über ein geheimes `[MERKE: ...]`-Tag dauerhaft als Stichpunktliste im ioBroker ab.
* 🌐 **Intelligente Live-Websuche (Tavily):** Bei Fragen zu Wetter, Datum, Nachrichten oder Sportergebnissen erkennt Node-RED Signalwörter automatisch und liefert aktuelle Web-Fakten an das Sprachmodell.
* 📡 **Kabellose OTA-Updates & Stiller Test-Webhook:** Firmware-Änderungen lassen sich direkt per WLAN (`ArduinoOTA`) in das geschlossene 3D-Druck-Gehäuse flashen. Über `GET /simulate?text=...` können Gespräche und Lern-Funktionen komplett lautlos ohne Aktivität der Box getestet werden.
* ⚙️ **Komfortable Eltern-Steuerung:** Charakter, API-Keys, spontane Tagesaufträge (z. B. *Zähneputzen* oder *Hausaufgaben*), Wissen über das Kind und Erinnerungszeiten lassen sich jederzeit bequem unter `0_userdata.0.Tomte` anpassen.

---

## 📂 Aufbau des Repositorys

* **`Hardware/`**
  * `3D-Druck/3MF/` & `3D-Druck/STL/` – Passende Druckdateien für das Wichteltür- & Lagerfeuer-Gehäuse
  * `BOM_und_Verkabelung.md` – Stückliste (Sourcing), Lötbrücken-Hinweis & Schaltplan
* **`Software/Arduino/AI_Wichtel_ESP32/`** – Modularer Arduino-Sketch für den ESP32-S3:
  * `AI_Wichtel_ESP32.ino` – Hauptprogramm (`setup()`, `ArduinoOTA` & `loop()`)
  * `config.example.h` – Vorlage für WLAN, Server-IP, OTA-Passwort & Pins (lokal als `config.h` speichern, wird per `.gitignore` geschützt)
  * `leds_and_display.ino` – Sprossenfenster-Animation, Schneeflocken, Schlafmodus & Lagerfeuer-LEDs
  * `audio_and_network.ino` – I2S-Mikrofonaufnahme, knackfreies Audio-Streaming (`10 ms` Fade-In) & Briefkasten-Abruf
* **`Software/IO_broker/`**
  * `Anleitung_ioBroker.md` – Schritt-für-Schritt-Einrichtung für Raspberry Pi, ioBroker & Node-RED
  * Modulare Node-RED-Flows (`1_tomte_eingaenge.json`, `2_tomte_gehirn.json`, `3_tomte_ausgabe.json`, `4_tomte_kalender_wecker.json`, `5_tomte_briefkasten.json`)
* **`OPL/`** & **`media/`** – Open-Parts-List / Dokumentation sowie Bilder & GIFs für die Projektbeschreibung

---

## 📌 Pin-Belegung (ESP32-S3 N16R8)

| Bauteil | Pin am Bauteil | ESP32-S3 Pin | Funktion / Hinweis |
| :--- | :--- | :--- | :--- |
| **INMP441** *(Mikrofon)* | `WS` / `SCK` / `SD` | **`GPIO 4`** / **`5`** / **`6`** | `L/R` auf `GND`, `VDD` auf `3.3V` |
| **MAX98357A** *(Verstärker)* | `LRC` / `BCLK` / `DIN` | **`GPIO 7`** / **`15`** / **`16`** | `VIN` auf `5V` (mit `47 µF` Elko gepuffert) |
| **MAX98357A** *(Shutdown)* | `SD` | **`GPIO 17`** | Dauerhaft `HIGH` (verhindert Einschalt-Plopp) |
| **OLED 0,96"** *(I2C)* | `SDA` / `SCL` | **`GPIO 8`** / **`9`** | `VCC` auf `3.3V`, Adresse `0x3C` |
| **12x WS2812B** *(Lagerfeuer)* | `DIN` | **`GPIO 10`** | `+5V` auf `5V` |
| **2x WS2812B** *(Briefkasten)* | `DIN` | **`GPIO 11`** | In Reihe geschaltet (`+5V` auf `5V`) |
| **Lagerfeuer-Taste** *(Sprechen)* | Pol 1 / Pol 2 | **`GPIO 12`** ↔ **`GND`** | Parallel zum onboard `BOOT`-Taster (`GPIO 0`) |
| **Briefkasten-Taste** *(Termin)* | Pol 1 / Pol 2 | **`GPIO 13`** ↔ **`GND`** | Spielt wartende Wichtelpost ab (`INPUT_PULLUP`) |

---

## 🚀 Schnellstart in 3 Schritten

1. **Hardware & 3D-Druck:** Gehäuseteile aus `Hardware/3D-Druck/` drucken, Bauteile nach der Pin-Tabelle anschließen (inkl. `SD` auf `GPIO 17` und optionalem `47 µF` Stützkondensator an `VIN`/`GND` der Endstufe) und auf dem ESP32-S3 das Lötpad `IN-OUT` neben der USB-Buchse brücken.
2. **Backend einrichten:** Auf dem Raspberry Pi `ffmpeg` und `edge-tts` installieren, die Datenpunkte unter `0_userdata.0.Tomte` anlegen (`Groq_Key`, `Tavily_Key`, `Charakter`, `Auftrag`, `Gedaechtnis`, `Wissen_ueber_Abby`, `Zeitplan`, `Einmal_Termine`) und die 5 Node-RED-Flows aus `Software/IO_broker/` importieren.
3. **Firmware flashen:** Im Ordner `Software/Arduino/AI_Wichtel_ESP32/` die Datei `config.example.h` zu `config.h` kopieren, WLAN-Daten und ioBroker-IP eintragen, in der Arduino IDE **`OPI PSRAM`** sowie ein **OTA-Partition-Schema** aktivieren und hochladen.

---

*Viel Freude beim Nachbauen und eine magische Advents- und Weihnachtszeit!* 🎄
