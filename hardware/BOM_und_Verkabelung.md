# 🛠️ Stückliste (Sourcing) & Hardware-Aufbau

## 📦 Verbaute Komponenten (BOM)
1. **Mikrocontroller:** ESP32-S3-DevKitC-1 (**N16R8** – 16 MB Flash, 8 MB OPI PSRAM)
2. **Mikrofon:** INMP441 Omnidirektionales I2S-Mikrofonmodul
3. **Audio-Verstärker:** MAX98357A I2S Class-D Mono-Verstärker (3W)
4. **Lautsprecher:** Mini-Lautsprecher 4 Ohm / 3 Watt (40 mm)
5. **Display:** 0,96 Zoll OLED Display (SSD1306, I2C, 128x64 Pixel)
6. **Beleuchtung:** 12x WS2812B NeoPixel (LED-Streifen oder Ring)
7. **Bedienung:** 
   * 1x Mikrotaster oder Magnetschalter/Reed-Kontakt (Wichteltür)
   * 1x Mikrotaster (Schlaf-/Wach-Modus)
8. **Optionaler Akku-Betrieb:** 
   * 1S LiPo-Akku (3,7 V)
   * TP4056 Lademodul (6-Pin-Version mit integriertem Tiefentladeschutz: `B+`, `B-`, `OUT+`, `OUT-`)
   * Mechanischer Ein-/Ausschalter (Schiebe- oder Kippschalter)
   * Stützkondensator (Elko 100 µF bis 470 µF, min. 6,3 V) gegen Spannungsspitzen

---

## ⚠️ Wichtige Hardware-Besonderheiten (ESP32-S3)
* **Lötbrücke `IN-OUT`:** Auf der Oberseite des ESP32-S3-Boards muss das kleine Lötpad `IN-OUT` neben der USB-Buchse mit einem Tropfen Lötzinn gebrückt werden, damit am `5V`-Pin die 5 Volt für Verstärker und NeoPixels anliegen.
* **Gemeinsame Masse (`GND`):** Alle Bauteile müssen miteinander verbundenes `GND` haben.
* **Sicherheit bei Akku-Betrieb:** Da `IN-OUT` gebrückt ist, besteht eine direkte Verbindung zwischen USB-Buchse und `5V`-Pin. Niemals gleichzeitig den LiPo-Akku an `5V` und ein USB-Kabel an den ESP32 anschließen! Immer zuerst den Hauptschalter am Akku ausschalten.

---

# 📌 Pin-Belegung (ESP32-S3 N16R8)

Diese Übersicht zeigt alle aktuell angeschlossenen sowie in der Firmware vorbereiteten Komponenten für den **ESP32-S3-DevKitC-1 (N16R8)**.

## 🔌 Übersichtstabelle

| Bauteil | Pin am Bauteil | Pin am ESP32-S3 | Funktion / Hinweis |
| :--- | :--- | :--- | :--- |
| **INMP441** *(Mikrofon)* | `WS` | **`GPIO 4`** | Wort-Takt (Left/Right Clock) |
| | `SCK` | **`GPIO 5`** | Bit-Takt (Serial Clock) |
| | `SD` | **`GPIO 6`** | Audio-Daten vom Mikrofon |
| | `L/R` | **`GND`** | Wählt den linken Kanal (zwingend erforderlich!) |
| | `VDD` / `GND` | **`3.3V`** / **`GND`** | Stromversorgung (nur 3,3 V!) |
| **MAX98357A** *(Verstärker)* | `LRC` | **`GPIO 7`** | Left/Right Clock |
| | `BCLK` | **`GPIO 15`** | Bit-Takt |
| | `DIN` | **`GPIO 16`** | Audio-Daten zum Lautsprecher |
| | `VIN` / `GND` | **`5V`** / **`GND`** | Stromversorgung (läuft über geschlossene `IN-OUT`-Brücke) |
| **OLED Display** *(0,96" I2C)* | `SDA` | **`GPIO 8`** | I2C-Datenleitung (400 kHz) |
| | `SCL` | **`GPIO 9`** | I2C-Taktleitung |
| | `VCC` / `GND` | **`3.3V`** / **`GND`** | Stromversorgung (I2C-Adresse `0x3C`) |
| **12x NeoPixels** *(WS2812B)* | `DIN` *(Daten)* | **`GPIO 10`** | Datenleitung (in Software auf max. 350 mA begrenzt) |
| | `+5V` / `GND` | **`5V`** / **`GND`** | Stromversorgung (läuft über geschlossene `IN-OUT`-Brücke) |
| **BOOT-Knopf** *(onboard)* | *(eingebaut)* | **`GPIO 0`** | Parallel zum Tür-Taster (zum Debuggen) |
| **Tür-Taster / Reed-Kontakt** | Pol 1 / Pol 2 | **`GPIO 12`** ↔ **`GND`** | Zuhören, solange geschlossen (`INPUT_PULLUP`) |
| **Schlaf-/Wach-Taster** | Pol 1 / Pol 2 | **`GPIO 13`** ↔ **`GND`** | Kurzer Druck: Schlafmodus an/aus (`INPUT_PULLUP`) |

## ⚠️ Wichtige Hinweise zur Verkabelung
* **Gemeinsame Masse (`GND`):** Alle Bauteile müssen miteinander verbundenes `GND` haben.
* **Lötbrücke `IN-OUT`:** Auf der Oberseite des ESP32-S3-Boards neben der USB-Buchse muss das `IN-OUT`-Pad mit Lötzinn gebrückt sein, damit am `5V`-Pin die 5 Volt für Verstärker und LEDs anliegen.
* **Schutz bei Akku-Betrieb:** Da `IN-OUT` gebrückt ist, niemals gleichzeitig den 1S LiPo-Akku an `5V` und ein USB-Kabel an den ESP32 anschließen – immer zuerst den Hauptschalter am Akku ausschalten.
* **Taster ohne Vorwiderstand:** Beide externen Taster (`GPIO 12` und `GPIO 13`) nutzen die internen Pull-Up-Widerstände (`INPUT_PULLUP`) des ESP32 und schalten direkt gegen **`GND`**.

---

## 🔋 Schaltplan für den mobilen 1S LiPo-Betrieb

```text
  [1S LiPo Akku 3,7V]
     │ (+)        │ (-)
     ▼            ▼
  ┌─────────────────────┐
  │  TP4056 Lademodul   │  <-- USB-C Buchse nur zum Akku-Laden nutzen!
  │  (mit Schutz-IC)    │
  └─────────────────────┘
     │ OUT+       │ OUT-
     ▼            │
  [Hauptschalter] │
     │            │
     ├────────────┼──────► [ESP32-S3]        (OUT+ an 5V, OUT- an GND)
     ├────────────┼──────► [MAX98357A Amp]   (OUT+ an VIN, OUT- an GND)
     └────────────┴──────► [12x NeoPixels]   (OUT+ an 5V/DIN, OUT- an GND)
```

*(Tipp: Einen 100–470 µF Elko zwischen `OUT+` und `OUT-` schalten – langer Pin / Plus an `OUT+`, weißer Streifen / Minus an `OUT-` –, um Knacken beim Start der Sprachausgabe zu verhindern).*
