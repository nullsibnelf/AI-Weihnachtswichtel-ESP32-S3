# 📬 Wichtel-Briefkasten, Kalender-Wecker & Handy-Steuerung

Neben freien Gesprächen über das Lagerfeuer kann **Tomte** feste Erinnerungen, spontane Sofort-Nachrichten und einmalige Termine per **Wichtel-Briefkasten** ankündigen.

---

## 🔔 Wie der Briefkasten-Alarm funktioniert

1. **Alarm-Auslösung:** Sobald ein Termin fällig ist oder eine Sofort-Wichtelpost eintrifft, sendet Node-RED ein Signal (`GET /alarm`) an den ESP32.
2. **MP3-Glocke & Regenbogen-LEDs:** Tomte wacht auf, läutet über den Lautsprecher die hinterlegte MP3-Glocke (sofort 1-mal und danach alle **2 Minuten**, insgesamt bis zu **5-mal**) und lässt die **2 Briefkasten-LEDs (`GPIO 11`)** durchgängig regenbogenfarben pulsieren.
3. **Abhören auf Knopfdruck:** Sobald auf die **Briefkasten-Taste (`GPIO 13`)** gedrückt wird, stoppt der Alarm, die LEDs erlöschen und Tomte liest die Nachricht laut vor.

---

## 📅 Die zwei Kalender-Datenpunkte (`0_userdata.0.Tomte`)

### 1. Wiederkehrende Termine: `0_userdata.0.Tomte.Zeitplan`
Für feste Alltags-Routinen (bleiben dauerhaft erhalten; Zeilen mit `//` werden ignoriert):
```text
// Format: WOCHENTAGE | HH:MM | NACHRICHT (Mo,Di,Mi,Do,Fr,Sa,So oder * für täglich)
Mo,Di,Mi,Do,Fr | 07:15 | Guten Morgen Abby! Raus aus den Federn, die Schule wartet!
*              | 19:30 | Langsam wird es dunkel draußen. Zeit zum Zähneputzen!
```

### 2. Selbstlöschende Einzeltermine: `0_userdata.0.Tomte.Einmal_Termine`
Für einmalige Ereignisse – sobald das Datum und die Uhrzeit erreicht sind, löst Tomte den Alarm aus und **löscht die erledigte Zeile automatisch** wieder aus dem Datenpunkt:
```text
// Format: TT.MM.JJJJ | HH:MM | NACHRICHT
19.12.2026 | 17:00 | Hej Abby, vergiss nicht deine Reitstunde!
```

---

## 📱 Lokale Handy- & Sprachsteuerung (ohne Cloud-Zwang)

Über zwei HTTP-Endpunkte in Node-RED lassen sich Nachrichten und Termine direkt aus dem lokalen WLAN vom Smartphone (z. B. mit der Android-App **HTTP Shortcuts** und Tastatur-Spracheingabe oder über **ioBroker VIS**) an Tomte schicken:

* **Sofort-Wichtelpost (`GET`):**
  `http://DEINE_IOBROKER_IP:1880/google_post?text={nachricht}`
  *(Groq formuliert den Hinweis freundlich in Wichtelsprache um und löst sofort den Briefkasten-Alarm aus).*
* **Diktierter Einmal-Termin (`GET`):**
  `http://DEINE_IOBROKER_IP:1880/google_kalender?text={nachricht}`
  *(Groq wandelt freie Spracheingaben wie „Reitstunde heute um 17 Uhr“ automatisch ins Format `TT.MM.JJJJ | HH:MM | Nachricht` um und trägt sie in `Einmal_Termine` ein).*
