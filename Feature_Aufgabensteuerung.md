# 🪄 Aufgabensteuerung & Alltags-Tipps für Eltern

Damit Tomte im Kinderzimmer nicht nur Geschichten erzählt, sondern dich im Alltag spielerisch unterstützt (z. B. beim Zähneputzen, Aufräumen oder Erinnern an Termine), stehen dir im ioBroker und per Smartphone verschiedene Werkzeuge zur Verfügung.

---

## 1. Spontane Tagesaufträge (`0_userdata.0.Tomte.Auftrag`)

Wenn du unter `0_userdata.0.Tomte.Auftrag` einen Satz einträgst (z. B. *„Abby soll heute unbedingt ihre Musikmappe für morgen einpacken“*), baut Tomte diesen Hinweis unauffällig und charmant in das **nächste Gespräch** ein.

### Automatisches Zurücksetzen nach dem Gespräch (optional)
Damit Tomte denselben Auftrag nicht bei jedem weiteren Knopfdruck wiederholt, kannst du den Datenpunkt nach einem Gespräch automatisch leeren lassen:
* **Per ioBroker Blockly / JavaScript:** Überwache `0_userdata.0.Tomte.Gedaechtnis` auf Aktualisierung (`on({id: '0_userdata.0.Tomte.Gedaechtnis'})`). Sobald sich das Gedächtnis ändert, prüfst du, ob `Auftrag` gefüllt war, und setzt ihn mit einer Verzögerung von 10 Sekunden wieder auf `""`.
* **Per Zeitplan (Nacht-Reset):** Setze `0_userdata.0.Tomte.Auftrag` täglich um `23:59 Uhr` per Cron-Job automatisch auf leer.

---

## 2. Wiederkehrender Wochen-Zeitplan (`0_userdata.0.Tomte.Zeitplan`)

Für feste Rituale (Aufstehen, Zähneputzen, Schlafenszeit) nutzt Tomte den Briefkasten-Wecker. Trage die Regeln zeilenweise im Format `Wochentag | HH:MM | Nachricht` ein:

```text
// Format: Tag | Uhrzeit | Wichtel-Ansage (Zeilen mit // werden ignoriert)
Mo,Di,Mi,Do,Fr | 07:15 | Guten Morgen Abby! Zeit zum Aufstehen und Zähneputzen.
Mo,Di,Mi,Do,Fr | 19:30 | Hej Abby, mein Lagerfeuer wird langsam müde. Mach dich bitte bettfertig!
Sa,So | 09:00 | Ein wunderschönes Wochenende! Hast du schon gefrühstückt?
* | 18:00 | Kurzer Check: Ist der Schulranzen für morgen schon gepackt?
```

* **Erlaubte Tageskürzel:** `Mo`, `Di`, `Mi`, `Do`, `Fr`, `Sa`, `So` (mehrere mit Komma trennen) oder `*` für jeden Tag.

---

## 3. Selbstlöschende Einzeltermine (`0_userdata.0.Tomte.Einmal_Termine`)

Für einmalige Ereignisse (Arzttermin, Kindergeburtstag, Oma kommt zu Besuch) nutzt du das Format `TT.MM.JJJJ | HH:MM | Nachricht`:

```text
27.12.2026 | 15:00 | Hej Abby, in einer Stunde kommt Oma zu Besuch!
04.01.2027 | 16:30 | Vergiss nicht deine Reitsachen, gleich geht es los zum Stall!
```

* Sobald die Uhrzeit erreicht ist, löst Tomte den Briefkasten-Alarm aus und **löscht die erledigte Zeile automatisch** aus dem Datenpunkt.

---

## 4. Steuerung per Smartphone-Sprachbefehl (Google Assistant / Apple Kurzbefehle)

Über zwei eingebaute Node-RED-Webhooks kannst du Tomte direkt vom Handy aus füttern, ohne den ioBroker öffnen zu müssen:

### A) Spontane Briefkasten-Post senden (`GET /google_post`)
Rufe per Kurzbefehl oder HTTP-Request folgende URL auf (den Parameter `text` URL-kodiert übergeben):
```text
http://<IOBROKER-IP>:1880/google_post?text=Sag Abby bitte, dass es gleich Pfannkuchen gibt
```
* **Was passiert:** Groq formuliert deinen knappen Hinweis automatisch in eine herzliche Wichtel-Botschaft um, erzeugt die Audiodatei und lässt sofort den Briefkasten am Wichtelhaus regenbogenfarben pulsieren.

### B) Einzeltermin per Sprache diktieren (`GET /google_kalender`)
```text
http://<IOBROKER-IP>:1880/google_kalender?text=Erinnere Abby morgen um 16 Uhr ans Klavierüben
```
* **Was passiert:** Die KI rechnet relative Angaben wie *„morgen“* oder *„am Freitag“* anhand des aktuellen Datums in das exakte Format `TT.MM.JJJJ | HH:MM | Nachricht` um und hängt den Termin automatisch an `Einmal_Termine` an.

---

## 5. Langzeit-Gedächtnis pflegen (`0_userdata.0.Tomte.Wissen_ueber_Abby`)

Während Tomte spricht, speichert er neue Fakten über das Kind selbstständig als Stichpunktliste (maximal 25 Einträge) in diesem Datenpunkt.
* **Eltern-Tipp:** Du kannst hier jederzeit selbst Stichpunkte ergänzen (z. B. `- Hat bald Geburtstag am 14. Mai` oder `- Hat gerade ihr Seepferdchen geschafft`) oder veraltete Einträge löschen – Tomte baut diese Infos beim nächsten Gespräch ganz natürlich mit ein.

---

## 6. Stiller Test-Modus (`GET /simulate`)

Um neue Charakter-Beschreibungen, Tagesaufträge oder die Lern-Funktion zu testen, ohne dass die Box im Kinderzimmer aufwacht oder einen Ton von sich gibt, rufe im Browser auf:
```text
http://<IOBROKER-IP>:1880/simulate?text=Hallo Tomte, wie geht es dir?
```
