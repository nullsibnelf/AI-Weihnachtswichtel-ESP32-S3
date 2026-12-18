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
