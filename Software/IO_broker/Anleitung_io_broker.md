# ⚙️ Einrichtung: Raspberry Pi, ioBroker & Node-RED

## 1. Systempakete installieren (SSH)
Auf dem Raspberry Pi `ffmpeg` und `edge-tts` systemweit installieren:
* `sudo apt update && sudo apt install -y ffmpeg python3-pip`
* `sudo pip3 install edge-tts --break-system-packages`

## 2. Alarm-MP3 hochladen
1. Im **ioBroker** links auf **Dateien** gehen und den Ordner `0_userdata.0` wählen.
2. Die Datei `glocke.mp3` hochladen (liegt dann unter `/opt/iobroker/iobroker-data/files/0_userdata.0/glocke.mp3`).

## 3. Datenpunkte anlegen (`0_userdata.0.Tomte`)
Unter **Objekte** vier Datenpunkte vom Typ **Zeichenkette (String)** anlegen:
* `0_userdata.0.Tomte.Groq_Key` – Groq API-Key (`gsk_...` ohne Leerzeichen)
* `0_userdata.0.Tomte.Charakter` – Persönlichkeit, Gesprächsstil & Smart-Home-Tags (unterstützt `//` Kommentare)
* `0_userdata.0.Tomte.Auftrag` – Optionaler Tagesauftrag (z. B. Zähneputzen)
* `0_userdata.0.Tomte.Zeitplan` – Termin-Erinnerungen im Format `WOCHENTAGE | HH:MM | NACHRICHT` (z. B. `Mo,Di,Mi,Do,Fr | 07:15 | Guten Morgen Abby!`)

## 4. Node-RED Flow importieren
1. In Node-RED `IO_broker/node-red-flow.json` importieren.
2. Alle blauen `ioBroker get`-Bausteine einmal öffnen, um die lokale Instanz zu bestätigen.
3. In den beiden HTTP-Bausteinen die Groq-URLs prüfen (`.../audio/transcriptions` und `.../chat/completions`).
4. Im Baustein `ESP32 Alarm senden` die feste IP-Adresse des ESP32 eintragen (`http://DEINE_ESP32_IP/alarm`).
5. Optional an Ausgang 2 (Licht), 3 (Rollladen 0–100 %) oder 4 (Musik) einen `ioBroker out`-Baustein (Typ: `command`) anschließen und **Übernehmen (Deploy)** klicken.

## 5. Arduino IDE Einstellungen (ESP32-S3 N16R8)
* **Board:** `ESP32S3 Dev Module` (Paket `esp32` Version `3.1.1`)
* **PSRAM:** `OPI PSRAM` *(zwingend nötig!)* | **Flash:** `16MB` | **Partition:** `Huge APP`
* **Bibliotheken:** `FastLED`, `Adafruit GFX Library`, `Adafruit SSD1306`
