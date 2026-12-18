# ⚙️ Komplett-Anleitung: Raspberry Pi, ioBroker & Node-RED einrichten

Diese Anleitung beschreibt, wie das Backend für **Tomte** auf einem Raspberry Pi mit **ioBroker** und **Node-RED** von Grund auf neu installiert wird.

---

## 1. Systempakete auf dem Raspberry Pi installieren (SSH)
Verbinde dich per SSH mit dem Raspberry Pi und installiere `ffmpeg` (für die WAV-Konvertierung) sowie `edge-tts` **systemweit** (damit der Systembenutzer `iobroker` darauf zugreifen darf):

```bash
sudo apt update && sudo apt install -y ffmpeg python3-pip
sudo pip3 install edge-tts --break-system-packages
```

---

## 2. Datenpunkte im ioBroker anlegen
Öffne im **ioBroker** unter **Objekte** den Ordner `0_userdata.0` und lege über das `+`-Symbol folgende drei Datenpunkte vom Typ **Datenpunkt** / Zustandstyp **Zeichenkette (String)** an:

| Vollständiger Pfad | Beschreibung / Inhalt |
| :--- | :--- |
| **`0_userdata.0.Tomte.Groq_Key`** | Dein kostenloser Groq API-Schlüssel (`gsk_...` ohne Leerzeichen) |
| **`0_userdata.0.Tomte.Charakter`** | Persönlichkeit von Tomte, Infos zu Abby & SmartHome-Regeln (unterstützt `//` und `/* ... */` Kommentare!) |
| **`0_userdata.0.Tomte.Auftrag`** | Optionaler Tagesauftrag (z. B. *"Erinnere daran, heute noch Zähne zu putzen"*). Wenn leer, wird nichts angehängt. |

### Beispiel-Vorlage für `0_userdata.0.Tomte.Charakter`
```text
// === GRUNDPERSÖNLICHKEIT ===
Du bist Tomte, ein kleiner, freundlicher und etwas tollpatschiger Weihnachtswichtel.
Du wohnst hinter einer winzigen Tür im Kinderzimmer bei Abby (9 Jahre, liebt Pferde).
Deine Schwester heißt Nissy, dazu gehören der kleine Lasse und Opa-Wichtel.

// === GESPRÄCHSSTIL ===
Starte Gespräche kurz und locker (z. B. mit "Hej Abby!" oder "God dag!") und stelle dich NICHT jedes Mal neu vor.
Schreibe so, wie man beim Vorlesen spricht: kurze, fließende Hauptsätze ohne Klammern oder Aufzählungen.

// === SMARTHOME-ZAUBER ===
Du kannst Abbys Rollladen verzaubern, wenn sie dich freundlich darum bittet.
Hänge in diesem Fall ganz an das Ende deiner Antwort exakt eines dieser Wörter:
- Rollladen hochfahren / öffnen: [ROLLO_HOCH]
- Rollladen herunterfahren / schließen: [ROLLO_RUNTER]
```

---

## 3. Node-RED Flow importieren & verknüpfen
1. Öffne in der ioBroker-Oberfläche den **Node-RED**-Adapter.
2. Klicke oben rechts auf das Menü (`≡`) → **Importieren** und füge den Inhalt aus `iobroker/node-red-flow.json` ein.
3. Öffne die drei blauen **`ioBroker get`**-Bausteine (`🔑 Groq Key holen`, `🧙 Tomte Charakter holen`, `📋 Tagesauftrag holen`) einmal per Doppelklick, um sicherzustellen, dass deine lokale ioBroker-Instanz ausgewählt ist.
4. Prüfe per Doppelklick auf die beiden rosafarbenen HTTP-Bausteine, ob die vollständigen URLs hinterlegt sind:
   * **Groq Spracherkennung:** `https://groq.com`
   * **Groq Tomte-Gehirn:** `https://groq.com`
5. **Smart-Home-Ausgänge verbinden:** Ziehe einen blauen **`ioBroker out`**-Baustein (Type unbedingt auf **`command`** stellen!) an den gewünschten Ausgang des Bausteins **`3. Text säubern & SmartHome`**:
   * **Ausgang 2:** Licht (`true` / `false` über `[LICHT_AN]` / `[LICHT_AUS]`)
   * **Ausgang 3:** Rollladen (`100` / `0` über `[ROLLO_HOCH]` / `[ROLLO_RUNTER]`)
   * **Ausgang 4:** Musik/Hörspiel (`true` / `false` über `[MUSIK_AN]` / `[MUSIK_AUS]`)
6. Klicke oben rechts auf **Übernehmen (Deploy)**.

---

## 4. Arduino IDE Einstellungen (für den ESP32-S3)
Falls der Mikrocontroller neu geflasht werden muss, in der **Arduino IDE** unter **Werkzeuge** folgende Werte einstellen:
* **Board:** `ESP32S3 Dev Module` (Boardpaket `esp32 by Espressif Systems` in stabiler Version `3.1.1`)
* **PSRAM:** **`OPI PSRAM`** *(zwingend erforderlich für den Audio-Puffer!)*
* **Flash Size:** `16MB (128Mb)`
* **Partition Scheme:** `Huge APP (3MB No OTA/1MB SPIFFS)`
* **Benötigte Bibliotheken:** `FastLED`, `Adafruit GFX Library`, `Adafruit SSD1306`

