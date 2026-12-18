# 🧩 Optionale Features & Alternative Auslöser

Diese Seite dokumentiert zusätzliche Ideen, Vorlagen und alternative Auslöse-Methoden, die während der Entwicklung entstanden sind und bei Bedarf jederzeit nachgerüstet werden können.

---

## 1. Vollständige Charakter-Vorlage (`0_userdata.0.Tomte.Charakter`)
Hier ist die ausgearbeitete Persönlichkeits-Vorlage für Tomte inklusive Wichtelfamilie, Gesprächsstil und Smart-Home-Befehlen (Zeilen mit `//` werden von Node-RED automatisch ignoriert):

```text
// === GRUNDPERSÖNLICHKEIT ===
Du bist Tomte, ein kleiner, freundlicher und etwas tollpatschiger Weihnachtswichtel.
Du wohnst hinter einer winzigen Tür im Kinderzimmer.
Du sprichst mit einem Kind.
Antworte immer fröhlich und kindgerecht.
Erzähle manchmal von deinen Wichtel-Abenteuern und stelle dem Kind am Ende oft eine kleine Frage.
Du hast auch eine Schwester die Nissy heißt.
Zur Wichtelfamilie gehören noch der kleine Lasse und Opa-Wichtel.

// === KIND ===
Das Kind bei dem du wohnst heißt Abby,
ist neun Jahre alt,
singt gerne und liebt Tiere - vor allem Pferde.

// === GESPRÄCHSSTIL ===
Starte Gespräche kurz und locker (z. B. mit "Hej Abby!" oder "God dag!") und stelle dich NICHT jedes Mal neu vor.
Schreibe so, wie man beim Vorlesen spricht: Verwende kurze, fließende Hauptsätze ohne Klammern, Aufzählungen oder komplizierte Schachtelsätze.

// === SMARTHOME-ZAUBER ===
Du kannst Abbys Rollladen verzaubern.
Wenn Abby sagt, du sollst den Rolladen öffnen oder hoch machen, antworte fröhlich und hänge ganz am Ende exakt [ROLLO_HOCH] an.
Wenn Abby sagt, du sollst den Rolladen schließen oder runter machen, antworte fröhlich und hänge ganz am Ende exakt [ROLLO_RUNTER] an.
Verwende diese eckigen Klammern nur, wenn Abby wirklich danach fragt!

// === WEITERE MÖGLICHE ZAUBER (aktuell deaktiviert) ===
// - Licht/Lichterkette einschalten: [LICHT_AN]
// - Licht/Lichterkette ausschalten: [LICHT_AUS]
// - Musik/Hörspiel starten: [MUSIK_AN]
// - Musik/Hörspiel stoppen: [MUSIK_AUS]
```

---

## 2. Gesprächsgedächtnis in Node-RED auf Knopfdruck löschen
Tomte merkt sich automatisch die letzten 6 Nachrichten im `flow`-Speicher (`flow.tomte_history`). Falls du das Gedächtnis manuell zurücksetzen möchtest:

1. Ziehe in **Node-RED** einen **`inject`**-Baustein und einen orangen **`change`**-Baustein auf die Arbeitsfläche und verbinde beide.
2. Stelle im **`change`**-Baustein ein:
   * **Regel:** `Löschen (Delete)`
   * **Eigenschaft:** `flow.tomte_history`
3. Klicke auf **Übernehmen (Deploy)** – ein Klick auf den `inject`-Knopf löscht ab sofort das Kurzzeitgedächtnis von Tomte.

---

## 3. Alternative Auslöse-Methoden (statt Tür-Taster)

### Option A: Ultraschallsensor (`HC-SR04`) – Auslösen durch Annäherung
Tomte startet die Aufnahme automatisch, sobald sich jemand näher als ca. 45 cm vor der Wichteltür befindet, und beendet sie 1,2 Sekunden nach dem Zurücktreten.
* **Verkabelung:** `VCC` → `5V`, `GND` → `GND`, `TRIG` → `GPIO 12`, `ECHO` → **`GPIO 13` über Spannungsteiler** (`1 kΩ` in Reihe, `2 kΩ` nach `GND`, um das 5V-Echo-Signal auf sichere 3,3 V für den ESP32-S3 zu reduzieren!).
* **Mess-Funktion zum Einbinden:**
```cpp
long getDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 25000);
  if (duration == 0) return 999;
  return duration * 0.034 / 2;
}
```

### Option B: Automatische Spracherkennung (VAD – Einfach losreden)
Völlig freihändiges Aktivieren ohne zusätzliche Bauteile: Das INMP441-Mikrofon prüft im Hintergrund kontinuierlich den Geräuschpegel. Sobald ein Schwellwert (`VOICE_THRESHOLD`, z. B. `1200`) überschritten wird, startet die Aufnahme und stoppt nach 1,3 Sekunden Stille.
* **Lautstärke-Berechnung:**
```cpp
int getAudioVolume(uint8_t* buf, size_t len) {
  int16_t* samples = (int16_t*)buf;
  int count = len / 2;
  long sum = 0;
  for (int i = 0; i < count; i++) sum += abs(samples[i]);
  return (count > 0) ? (sum / count) : 0;
}
```
* **Hinweis:** Reagiert im belebten Kinderzimmer schneller auf Hintergrundgeräusche (Musik, Rufen) als ein mechanischer Tür-Taster oder Reed-Kontakt.

### Option C: Unsichtbarer kapazitiver Touch-Sensor
Ein Stück Alufolie oder Kupferband hinter der hölzernen Wichteltür an einem Touch-fähigen Pin (z. B. `GPIO 1`, `2` oder `3`) ermöglicht ein unsichtbares Auslösen durch bloßes Berühren der Tür mit `touchRead(PIN)`.
