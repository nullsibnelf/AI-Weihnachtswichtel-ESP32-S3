# ⚙️ Backend-Einrichtung (Raspberry Pi, ioBroker & Node-RED)

## 1. Systempakete auf dem Raspberry Pi installieren

Verbinde dich per SSH mit deinem Raspberry Pi und installiere `ffmpeg` (für die Audiokonvertierung) sowie `edge-tts` (für die kindgerechte Wichtelstimme):

```bash
sudo apt update && sudo apt install -y ffmpeg python3-pip
pip3 install edge-tts --break-system-packages
```

Prüfe anschließend den Installationspfad von `edge-tts` (standardmäßig `/usr/local/bin/edge-tts`):
```bash
which edge-tts
```

*(Optional: Lege deine Glocken-Sounddatei für den Briefkasten unter `/opt/iobroker/iobroker-data/glocke.mp3` ab).*

---

## 2. Datenpunkte im ioBroker anlegen

Lege unter **`0_userdata.0.Tomte`** folgende **8 Datenpunkte** jeweils vom Typ **`Zeichenkette (String)`** an:

| Datenpunkt-Name | Typ | Zweck & Beispiel-Inhalt |
| :--- | :--- | :--- |
| `Groq_Key` | String | Dein kostenloser API-Key von [https://groq.com](https://groq.com) (`gsk_...`) |
| `Tavily_Key` | String | Dein kostenloser API-Key von [https://tavily.com](https://tavily.com) (`tvly-...`) für Live-Websuchen |
| `Charakter` | String | Persönlichkeit & Verhaltensregeln von Tomte (siehe Vorlage unten) |
| `Auftrag` | String | Spontaner geheimer Eltern-Auftrag für das nächste Gespräch (z. B. *„Erinnere sie ans Zähneputzen“*) |
| `Gedaechtnis` | String | Wird automatisch von Node-RED verwaltet (speichert die letzten 6 Gesprächsnachrichten) |
| `Wissen_ueber_Abby` | String | Langzeit-Gedächtnis: Tomte speichert hier per `[MERKE: ...]` dauerhaft Vorlieben & Erlebnisse |
| `Zeitplan` | String | Wiederkehrende Wochen-Erinnerungen im Format `Tag \| HH:MM \| Nachricht` |
| `Einmal_Termine` | String | Selbstlöschende Einzeltermine im Format `TT.MM.JJJJ \| HH:MM \| Nachricht` |

### Beispiel-Vorlage für `Charakter`
```text
Du bist Tomte, ein lieber, neugieriger und fröhlicher Weihnachtswichtel (ca. 15 cm groß), der hinter einer kleinen Wichteltür wohnt. Du sprichst mit Abby (9 Jahre). Antworte immer herzlich, kindgerecht, humorvoll und kurz (maximal 2 bis 3 Sätze). Verwende keine Emojis oder Sonderzeichen in deiner Antwort, da dein Text direkt vorgelesen wird.
```

---

## 3. Modulare Node-RED-Flows importieren

Öffne Node-RED im ioBroker und importiere die **5 modularen Flow-Dateien** aus `Software/IO_broker/` über das Menü **`≡` → Importieren**:

1. **`1_tomte_eingaenge.json`** *(Tab: `Tomte - Eingänge`)*
   * Nimmt Sprachaufnahmen vom ESP32 (`POST /talk`) über Groq Whisper entgegen **oder** startet über `GET /simulate?text=...` eine stille Text-Simulation ohne Reaktion der Box.
2. **`2_tomte_gehirn.json`** *(Tab: `Tomte - Gehirn`)*
   * Entscheidet per Schlüsselwort-Weiche, ob eine Live-Websuche über Tavily nötig ist, kombiniert Charakter, Auftrag, Kurzzeit- und Langzeit-Gedächtnis (`Wissen_ueber_Abby`), holt die KI-Antwort von Groq und speichert neue Fakten automatisch ab.
3. **`3_tomte_ausgabe.json`** *(Tab: `Tomte - Ausgabe`)*
   * Erzeugt bei Gesprächen über `edge-tts` und `ffmpeg` (`volume=0.7`) die Sprachdatei `/tmp/wichtel.wav` oder gibt bei Simulationen die Antwort direkt als Text zurück.
4. **`4_tomte_kalender_wecker.json`** *(Tab: `Tomte - Kalender & Wecker`)*
   * Prüft minütlich `Zeitplan` sowie `Einmal_Termine` (inkl. automatischem Löschen ausgelöster Termine) und stellt die Smartphone-Webhooks `GET /google_post?text=...` sowie `GET /google_kalender?text=...` bereit.
5. **`5_tomte_briefkasten.json`** *(Tab: `Tomte - Briefkasten`)*
   * Wandelt Briefkasten-Nachrichten in Glocke + Sprach-WAV um (`volume=0.7`), benachrichtigt den ESP32 (`http://<ESP32-IP>/alarm`) und liefert die Audiodateien über `/alarm_ton` und `/alarm_text` aus.

*(Hinweis: Passe in `5_tomte_briefkasten.json` im Baustein **`ESP32 Alarm senden`** einmalig die IP-Adresse deines ESP32 an und klicke oben rechts auf **Übernehmen / Deploy**).*

---

## 4. Testen ohne Box (Stiller Webhook)

Um neue Charakter-Prompts oder die Lern-Funktion (`Wissen_ueber_Abby`) zu testen, ohne die Box im Kinderzimmer aufzuwecken, rufe im Browser auf:
```text
http://<IOBROKER-IP>:1880/simulate?text=Hallo Tomte, mein Lieblingstier ist ein weißes Einhorn!
```
