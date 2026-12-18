# 📋 Alltag mit Tomte: Aufgabensteuerung & Auto-Reset

Über den ioBroker-Datenpunkt **`0_userdata.0.Tomte.Auftrag`** kannst du Tomte jederzeit wie über einen geheimen Zettel eine aktuelle Aufgabe oder Erinnerung für Abby zustecken (z. B. Zähneputzen, Zimmer aufräumen oder Hausaufgaben).

---

## 1. Ablauf im Alltag (Standard-Verhalten)

1. **Aufgabe eintragen:**
   Öffne im ioBroker (oder auf dem Handy in deiner Smart-Home-App) das Objekt **`0_userdata.0.Tomte.Auftrag`** und trage dort einen kurzen Hinweis ein.
2. **Tomte baut den Hinweis ins Gespräch ein:**
   Sobald Abby das nächste Mal mit Tomte spricht, liest Node-RED den Datenpunkt aus und hängt ihn im Hintergrund an Tomtes System-Prompt an. Tomte verpackt die Erinnerung daraufhin spielerisch in seine nächste Antwort.
3. **Erinnerung bleibt aktiv, bis sie gelöscht wird:**
   Solange Text im Datenpunkt steht, behält Tomte das Thema im Hinterkopf und hakt bei Bedarf freundlich nach.
4. **Aufgabe wieder leeren:**
   Sobald die Aufgabe erledigt ist, löschst du den Inhalt von **`0_userdata.0.Tomte.Auftrag`** wieder heraus. Ist das Feld leer, plaudert Tomte wieder ganz normal.

### 💡 Tipps für gute Formulierungen
Statt strenger Befehle (*„Sag ihr, sie soll sofort...“*) funktionieren kleine Wichtel-Geschichten am besten:
* **Zähneputzen:** *„Erzähle Abby, dass Nissy gerade ihre winzige Wichtel-Zahnbürste gesucht hat, und frage Abby spielerisch, ob sie ihre Zähne heute schon geputzt hat.“*
* **Zimmer aufräumen:** *„Erwähne nebenbei, dass du nachts fast über ein Spielzeug auf dem Boden gestolpert wärst, und frage freundlich, ob ihr gemeinsam ein bisschen Ordnung zaubern wollt.“*
* **Hausaufgaben:** *„Frage Abby neugierig, ob sie heute schon ihre Hausaufgaben geschafft hat, weil Opa-Wichtel gerade ganz fleißig an seinen Wichtel-Büchern sitzt.“*

---

## 2. Optionales Add-on: „Selbstleerende Aufgaben“ (Einmal-Hinweis)

Wenn du möchtest, dass Tomte einen Auftrag **genau einmal** im nächsten Gespräch anspricht und sich der Datenpunkt **`0_userdata.0.Tomte.Auftrag`** danach **automatisch selbst wieder leert**, kannst du in Node-RED diesen kleinen Baustein ergänzen:

### Einrichtung in Node-RED (in 30 Sekunden)
1. Ziehe aus der linken Leiste (Kategorie *ioBroker*) einen hellblauen **`ioBroker out`**-Baustein auf deine Arbeitsfläche.
2. Verbinde seinen Eingang mit dem Ausgang des gelben Bausteins **`2. Tomte-Prompt bauen`** *(parallel zur Verbindung zu `Groq Tomte-Gehirn`)*.
3. Ziehe zusätzlich einen orangen **`change`**-Baustein dazwischen (also: `2. Tomte-Prompt bauen` → `change` → `ioBroker out`):
   * **Im `change`-Baustein:**
     * **Name:** `🧹 Auftrag leeren`
     * **Regel:** `Setzen (Set)` → `msg.payload` auf einen **leeren Text (`""`, Typ `string`)** setzen.
   * **Im `ioBroker out`-Baustein:**
     * **Topic:** `0_userdata.0.Tomte.Auftrag`
     * **Type:** **`value`** *(damit der Datenpunkt auf leer gesetzt wird)*
     * **Auto create:** Haken **rausnehmen**
4. Klicke oben rechts auf **Übernehmen (Deploy)**.

### Wirkung im Alltag
Sobald Tomte deine Nachricht einmal in seinen Prompt übernommen hat, wird das Feld `0_userdata.0.Tomte.Auftrag` im selben Moment wieder geleert – Tomte spricht das Thema also einmalig an und vergisst den Auftrag danach automatisch.
