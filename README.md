

# 🎅 Tomte – Der sprechende KI-Weihnachtswichtel

## 🎄 **Ein echtes Stück Weihnachtszauber für das Kinderzimmer:**
Hinter einer kleinen Wichteltür wohnt **Tomte**, ein KI-Sprachassistent in der Gestalt eines Wichnachtswichtels. Wenn dein Kind das Lagerfeuer berührt, wacht Tomte auf, blinzelt aus seinem kleinen Fenster, erzählt Wichtelgeschichten, hört aufmerksam zu und antwortet mit echter Wichtelstimme – inklusive eigenem Gedächtnis, Wichtel-Post und einer integrierten Kinderlieder-Musikbox! Er reagiert ausschließlich auf Tastendruck oder Kalendereinträge, kein permanentes lauschen im Kinderzimmer.

---

## 📸 Einblicke ins Wichtelhaus

|<img src="media/PXL_20261219_065657787.jpg" width="380" alt="Testaufbau">|<img src="media/Wichtelhaus.png" width="380" alt="3D-Modell">|
| --- | --- |
|<img src="media/watching.gif" width="380" alt="Tomte guggt aus dem Fenster">|<img src="media/sleeping.gif" width="380" alt="Tomte schläft">|

---

## ✨ Besonderheiten des Projekts

* 🗣️ **Echte Gespräche statt starrer Sprachbefehle:** Kinder sprechen ganz natürlich mit Tomte – über den Kindergarten, Wünsche, Geschichten oder aktuelle Fragen (inklusive Live-Websuche für z.B. Wetter, Datum oder Sportergebnisse). Tomte kann auch mit vorher definierten Signalwörtern festgelegte Smarthome-Aktionen ausführen: Rollos steuern, Lichter einschalten u.v.m.
  
* 🧠 **Tomte merkt sich, was wichtig ist:** Über ein zweistufiges Gedächtnis in ioBroker erinnert sich Tomte an die letzten Gespräche *und* merkt sich langfristig Fakten über dein Kind (Lieblingsfarben, Freunde, Haustiere oder Hobbys).
  
* 📄 **integrierter Kalender:** Über 2 Datenpunkte gesteuert erinnert Tomte dein Kind sowohl an Regeltermine (Mo-Fr, 6:30: Spange schon geputzt?) als auch an Einzeltermine (Nächste Woche Montag Reittraining um 16:00)
  
* 🎶 **Integrierte Wichtel-Musikbox („Wichtel-Plattenladen“):** Wünscht sich dein Kind ein Kinderlied, legt Tomte es direkt aus seiner Sammlung auf. Kennt er das Lied noch nicht, flitzt er kurz in den „Wichtel-Plattenladen“, lädt es im Hintergrund herunter und meldet sich per Glöckchen mit der "Single" zurück. Ein kurzer Tastendruck genügt, um das Lied jederzeit wieder zu stoppen.

* ✉️ **Magischer Wichtel-Briefkasten & Eltern-Steuerung:** Eltern können über ioBroker jederzeit eine geheime Nachricht an Tomte schicken (z. B. Lob, kleine Aufgaben oder eine Erinnerung ans Aufräumen). Sobald Post da ist, läutet ein Glöckchen und die Briefkasten-LEDs leuchten – abgeholt wird die Nachricht per Knopfdruck am Briefkasten. Dies geht wahlweise über einen Browser, Tablet oder ein Handy.

* 🌙 **Automatische Schlafenszeit & Schlafmodus:** Ab 19:30 Uhr wird Tomte selbst müde, erinnert freundlich ans Zähneputzen und verabschiedet sich liebevoll – danach schläft er mit sanften „zZz“-Wölkchen auf dem Display ein.

* 🔒 **100 % unter deiner Kontrolle:** Kein Cloud-Abo, keine fremde App – die gesamte Logik läuft lokal auf deinem eigenen Smart-Home-Server (ioBroker mit Node-RED-Plugin, als Docker auf der NAS oder einem Raspberrypi). Der Sprachassistent ist nur aktiv, solange die Sprech-Taste gedrückt wird - es gibt keine Aufwach-Codewörter oder ein permanentes Ausspähen des Kinderzimmers.

---

## 🛠️ Verwendete Hardware im Wichtelhaus

* **Mikrocontroller:** ESP32-S3 N16R8 (16 MB Flash, 8 MB PSRAM)
* **Mikrofon:** INMP441 (I2S MEMS-Mikrofon, omnidirektional)
* **Verstärker & Lautsprecher:** MAX98357A (I2S Class-D Verstärker) + 3W / 4Ω Mini-Lautsprecher
* **Display:** 0,96" OLED Display (SSD1306, I2C, 128×64 Pixel) für Tomtes animierte Augen & Schneeflocken
* **Beleuchtung:** 12× WS2812B NeoPixel (Lagerfeuer-Flackern & Mund-Animation) + 2× WS2812B NeoPixel (Briefkasten-Signalisierung)
* **Bedienung:** 2× physische Taster gegen GND (Lagerfeuer zum Sprechen, Briefkasten zum Abholen, beide zum Stoppen von Liedern)

*(Die vollständige Stückliste und den Schaltplan findest du unter [Hardware/BOM_und_Verkabelung.md](Hardware/BOM_und_Verkabelung.md)).*

---

## 📂 Projektstruktur

* `media/` – Bilder für diese Dokumentation, Audio-Vorlagen für den Wichtel
* `Hardware/` – Stückliste (BOM), Pin-Belegung & Verkabelungsplan und 3D-Druck-Daten
* `Software/` – Komplettes ESP32-S3 Firmware-Projekt (`.ino` + `config.h`) und Projektdaten/Scripte für den IoBroker
* `OPL/` – Ideensammlung, was noch kommen kann

---

## 🚀 Schnellstart & Einrichtung

1. **Hardware aufbauen:** Komponenten gemäß [Hardware/BOM_und_Verkabelung.md](Hardware/BOM_und_Verkabelung.md) am ESP32-S3 N16R8 anschließen.
2. **ESP32-S3 flashen:**
   * Im Ordner `Software/Arduino/AI_Wichtel_ESP32/` die Datei `config.h` öffnen und WLAN-Zugangsdaten sowie die IP-Adresse deines ioBroker-Servers eintragen.
   * In der Arduino IDE **PSRAM: „OPI PSRAM“** aktivieren und den Sketch auf den ESP32-S3 hochladen (spätere Updates funktionieren bequem per WLAN/OTA).
3. **Server-Tools auf dem Raspberry Pi / ioBroker-Host installieren:**
   * `ffmpeg`, `edge-tts` und `yt-dlp` (inklusive Node.js als JS-Runtime in `/etc/yt-dlp.conf`) einrichten.
4. **ioBroker-Datenpunkte anlegen:**
   * Unter `0_userdata.0.Tomte.` folgende Datenpunkte (Typ: *Zeichenkette / String*) erstellen:
     * `Groq_Key` & `Tavily_Key` (deine kostenlosen API-Keys)
     * `Charakter` (Persönlichkeit & Sprechstil von Tomte)
     * `Auftrag` (optionaler geheimer Eltern-Hinweis für das nächste Gespräch)
     * `Gedaechtnis` & `Wissen_ueber_Abby` (werden von Tomte automatisch gepflegt)
     * `Vorhandene_Lieder` & `Lieder_Dislikes` (Verwaltung der Musikbox)
     * `Nachricht_an_Kind` & `Nachricht_Senden` (Typ: *Logikwert / Boolean* für den Briefkasten)
5. **Node-RED Flows importieren:**
   * Die JSON-Dateien aus `Software/Node-RED/` gemäß [Software/Node-RED/README.md](Software/Node-RED/README.md) in Node-RED importieren, auf **Übernehmen (Deploy)** klicken – und das Lagerfeuer berühren!

---

## 📄 Lizenz

Dieses Projekt steht unter der **MIT-Lizenz** – viel Freude beim Nachbauen und Verzaubern!
