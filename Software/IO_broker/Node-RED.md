# 🧠 Node-RED & ioBroker Einrichtung

Die gesamte Logik von **Tomte** ist in **5 übersichtliche Node-RED-Tabs** aufgeteilt:

1. **`Tomte - Eingänge`**: Empfängt Sprachaufnahmen (`POST /talk`) und Browser-Simulationen (`GET /simulate`), liest die API-Keys und transkribiert Sprache über Groq Whisper.
2. **`Tomte - Gehirn`**: Prüft auf Live-Websuche (Tavily), lädt Charakter, Eltern-Auftrag, Gedächtnis, Langzeit-Wissen und die Musik-Sammlung und steuert über Groq LLM die Antwort sowie die geheimen Funktions-Tags (`[MERKE]`, `[SINGE]`, `[HOLE_LIED]`, `[LIED_NEU]`, `[LIED_LOESCHEN]`).
3. **`Tomte - Ausgabe`**: Wandelt Tomtes Antwort per `edge-tts` in die gepitchte Wichtelstimme um – oder legt ein bereits vorhandenes Lied aus `/opt/iobroker/iobroker-data/lieder/` auf.
4. **`Tomte - Briefkasten`**: Reagiert auf Eltern-Nachrichten (`Nachricht_Senden`) und neue Plattenladen-Lieder, erzeugt Glöckchen + Audio und benachrichtigt den ESP32 über `GET /alarm`.
5. **`Tomte - Musikbox`**: Lädt gewünschte Kinderlieder im Hintergrund über `yt-dlp` herunter, konvertiert sie mit `ffmpeg` auf `24 kHz / 16-Bit Mono` (`-fflags +bitexact` für den sauberen 44-Byte-WAV-Header) und verwaltet Dislikes sowie Löschwünsche.

---

## 🔧 Server-Voraussetzungen (Raspberry Pi / Linux)

Für Sprachausgabe, Audio-Konvertierung und die Musikbox werden folgende Pakete und Verzeichnisse auf dem ioBroker-Host benötigt:

* **Pakete installieren:** `sudo apt update && sudo apt install -y ffmpeg nodejs python3-pip`
* **Python-Tools installieren:** `sudo pip3 install edge-tts yt-dlp --break-system-packages`
* **Lieder-Ordner anlegen:** `sudo mkdir -p /opt/iobroker/iobroker-data/lieder && sudo chown -R iobroker:iobroker /opt/iobroker/iobroker-data/lieder`
* **Node.js als JS-Runtime für `yt-dlp` hinterlegen:** `echo "--js-runtimes node" | sudo tee /etc/yt-dlp.conf`
* **Briefkasten-Glöckchen ablegen:** Speichere eine kurze MP3-Datei als `/opt/iobroker/iobroker-data/glocke.mp3`.

---

## ⚠️ Wichtige Node-RED Einstellungen (Stolpersteine vermeiden)

* **`file in`-Bausteine (`wichtel.wav laden`, `alarm_ton.wav laden`, `alarm_text.wav laden`):** Alle drei Bausteine müssen auf **Ausgabe: `Einzelnes Buffer-Objekt`** stehen, damit der `Content-Length`-Header für den ESP32-HTTP-Client korrekt gesetzt wird.
* **`ffmpeg` WAV-Header (`-fflags +bitexact`):** Beim Konvertieren von Musikdateien muss vor dem Ausgabepfad zwingend `-fflags +bitexact` stehen, damit `ffmpeg` den standardisierten **44-Byte-WAV-Header** ohne erweiterte Metadaten-Chunks schreibt.

---

## 📊 Benötigte ioBroker-Datenpunkte (`0_userdata.0.Tomte.`)

| Datenpunkt | Typ | Beschreibung |
| :--- | :--- | :--- |
| `Groq_Key` | String | Dein Groq API-Schlüssel (für Whisper & LLM) |
| `Tavily_Key` | String | Dein Tavily API-Schlüssel (für Live-Websuche) |
| `Charakter` | String | Rollenbeschreibung & Sprechstil von Tomte |
| `Auftrag` | String | Optionaler geheimer Eltern-Hinweis für das nächste Gespräch |
| `Gedaechtnis` | String | Automatisch geführtes Gesprächsbuch (letzte 15 Dialoge) |
| `Wissen_ueber_Abby` | String | Langzeit-Stichpunkte über Vorlieben, Freunde & Erlebnisse |
| `Vorhandene_Lieder` | String | Kommagetrennte Liste der bereits heruntergeladenen Lieder |
| `Lieder_Dislikes` | String | Kommagetrennte YouTube-IDs abgelehnter Lied-Versionen |
| `Nachricht_an_Kind` | String | Text für den Wichtel-Briefkasten |
| `Nachricht_Senden` | Boolean | Auf `true` setzen, um die Briefkasten-Post loszuschicken |
