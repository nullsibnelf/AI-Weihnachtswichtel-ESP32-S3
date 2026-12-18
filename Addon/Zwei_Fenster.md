# 🪟 Erweiterung: Zwei Wichtel-Fenster (Tomte wandert zwischen zwei Displays)

Mit einem zweiten 0,96"-OLED-Display (SSD1306) kann Tomte von einem Fenster zum anderen hinüberwandern. Da der **ESP32-S3** zwei hardwareseitige I2C-Schnittstellen (`Wire` und `Wire1`) besitzt, können beide Displays ihre Standard-Adresse (`0x3C`) behalten – ein Umlöten von Adress-Widerständen ist nicht nötig.

---

## 📌 Verkabelung des zweiten OLED-Displays

| Bauteil | Pin am 2. Display | Pin am ESP32-S3 | Hinweis |
| :--- | :--- | :--- | :--- |
| **OLED 2** *(Rechtes Fenster)* | **`SDA`** | **`GPIO 1`** | Zweiter I2C-Bus (`Wire1`) |
| | **`SCL`** | **`GPIO 2`** | Zweiter I2C-Bus (`Wire1`) |
| | **`VCC`** | **`3.3V`** | Gemeinsam mit Display 1 an `3.3V` |
| | **`GND`** | **`GND`** | Gemeinsame Masse |

*(Display 1 bleibt unverändert an `GPIO 8` (`SDA`) und `GPIO 9` (`SCL`) angeschlossen).*

---

## 💻 Code-Anpassungen für das Wandern

### 1. Pin-Definitionen und Display-Objekte ergänzen
Im oberen Bereich des Sketches das zweite Display (`Wire1`) definieren:

```cpp
#define OLED_SDA 8
#define OLED_SCL 9
#define OLED2_SDA 1
#define OLED2_SCL 2

Adafruit_SSD1306 display1(128, 64, &Wire, -1);
Adafruit_SSD1306 display2(128, 64, &Wire1, -1);

int activeWindow = 1;      // 1 = linkes Fenster, 2 = rechtes Fenster
bool isWalking = false;    // True, während Tomte hinüberwandert
int walkOffsetX = 0;       // Verschiebung der Augen beim Wandern
```

### 2. Beide I2C-Busse in `setup()` starten
In `setup()` beide Schnittstellen mit 400 kHz initialisieren:

```cpp
Wire.begin(OLED_SDA, OLED_SCL);
Wire.setClock(400000);
display1.begin(SSD1306_SWITCHCAPVCC, 0x3C);

Wire1.begin(OLED2_SDA, OLED2_SCL);
Wire1.setClock(400000);
display2.begin(SSD1306_SWITCHCAPVCC, 0x3C);
```

### 3. Zeichenfunktion für ein einzelnes Fenster (`drawSingleWindow`)
Die Zeichenfunktion erhält das jeweilige Display (`Adafruit_SSD1306 &disp`) und einen Schalter `bool showTomte`, ob Tomte gerade in diesem Fenster sichtbar ist (Schnee und Sprossenfenster werden immer auf beiden Displays gezeichnet):

```cpp
void drawSingleWindow(Adafruit_SSD1306 &disp, bool showTomte, int mode, int lookX, int lookY, int posX, int posY, bool withSnow) {
  disp.clearDisplay();

  if (showTomte) {
    int leftX = 36 + posX;
    int rightX = 92 + posX;
    int centerY = 30 + posY;

    if (mode == 1 || mode == 5) {
      disp.fillRoundRect(leftX - 13, centerY - 2, 26, 4, 2, SSD1306_WHITE);
      disp.fillRoundRect(rightX - 13, centerY - 2, 26, 4, 2, SSD1306_WHITE);
    } else if (mode == 4) {
      disp.fillCircle(leftX, centerY + 3, 12, SSD1306_WHITE);
      disp.fillCircle(leftX, centerY + 9, 11, SSD1306_BLACK);
      disp.fillCircle(rightX, centerY + 3, 12, SSD1306_WHITE);
      disp.fillCircle(rightX, centerY + 9, 11, SSD1306_BLACK);
    } else {
      int r = (mode == 2) ? 14 : 12;
      disp.fillCircle(leftX, centerY, r, SSD1306_WHITE);
      disp.fillCircle(rightX, centerY, r, SSD1306_WHITE);
      disp.fillCircle(leftX + lookX, centerY + lookY, 5, SSD1306_BLACK);
      disp.fillCircle(rightX + lookX, centerY + lookY, 5, SSD1306_BLACK);
      disp.fillCircle(leftX + lookX - 2, centerY + lookY - 2, 2, SSD1306_WHITE);
      disp.fillCircle(rightX + lookX - 2, centerY + lookY - 2, 2, SSD1306_WHITE);
      if (mode == 3) {
        disp.fillRect(leftX - 14, centerY - 16, 28, 6, SSD1306_BLACK);
        disp.fillRect(rightX - 14, centerY - 16, 28, 6, SSD1306_BLACK);
      }
    }
  }

  // Sprossenfenster & Fensterbrett darüberlegen
  disp.drawRoundRect(0, 0, 128, 64, 8, SSD1306_WHITE);
  disp.drawRoundRect(2, 2, 124, 60, 6, SSD1306_WHITE);
  disp.fillRect(2, 58, 124, 4, SSD1306_WHITE);
  disp.fillRect(61, 3, 6, 55, SSD1306_BLACK);
  disp.fillRect(62, 3, 4, 55, SSD1306_WHITE);
  disp.fillRect(3, 29, 122, 5, SSD1306_BLACK);
  disp.fillRect(3, 30, 122, 3, SSD1306_WHITE);

  if (mode == 5 && showTomte) {
    int step = (millis() / 450) % 4;
    disp.setTextColor(SSD1306_WHITE);
    if (step >= 1) { disp.setTextSize(1); disp.setCursor(74, 20); disp.print("z"); }
    if (step >= 2) { disp.setTextSize(1); disp.setCursor(86, 13); disp.print("Z"); }
    if (step >= 3) { disp.setTextSize(2); disp.setCursor(98, 5); disp.print("z"); }
  } else if (withSnow) {
    // Schneeflocken zeichnen (für Display 2 leicht versetzt über +40)
    int offset = (&disp == &display2) ? 40 : 0;
    for (int i = 0; i < NUM_FLAKES; i++) {
      int x = (flakeX[i] + offset) % 116 + 6;
      int y = flakeY[i];
      if (y >= 4 && y <= 56) {
        disp.drawPixel(x, y, SSD1306_WHITE);
        disp.drawPixel(x - 1, y, SSD1306_WHITE);
        disp.drawPixel(x + 1, y, SSD1306_WHITE);
        disp.drawPixel(x, y - 1, SSD1306_WHITE);
        disp.drawPixel(x, y + 1, SSD1306_WHITE);
      }
    }
  }

  disp.display();
}
```

### 4. Steuerungs-Funktion (`drawTomteEyes`) für beide Displays
Diese Funktion ersetzt die bisherige `drawTomteEyes(...)` und steuert beide Displays gleichzeitig (inklusive der Wander-Bewegung von links nach rechts und umgekehrt):

```cpp
void drawTomteEyes(int mode, int lookX = 0, int lookY = 0, int posX = 0, int posY = 0, bool withSnow = true) {
  if (withSnow) {
    // Schnee-Positionen einmal pro Frame aktualisieren
    for (int i = 0; i < NUM_FLAKES; i++) {
      flakeY[i] += flakeSpeed[i];
      if (random(0, 10) < 4) flakeX[i] = constrain(flakeX[i] + random(-1, 2), 5, 122);
      if (flakeY[i] > 57) { flakeY[i] = random(-50, -5); flakeX[i] = random(6, 122); }
    }
  }

  if (isWalking) {
    // Tomte wandert fließend von einem Fenster zum anderen
    if (activeWindow == 1) {
      // Wandert von links (Display 1) nach rechts (Display 2)
      drawSingleWindow(display1, true, 0, 5, 0, walkOffsetX, -12, withSnow);
      drawSingleWindow(display2, true, 0, 5, 0, walkOffsetX - 140, -12, withSnow);
      walkOffsetX += 8;
      if (walkOffsetX >= 140) {
        activeWindow = 2;
        isWalking = false;
        walkOffsetX = 0;
      }
    } else {
      // Wandert von rechts (Display 2) nach links (Display 1)
      drawSingleWindow(display2, true, 0, -5, 0, -walkOffsetX, -12, withSnow);
      drawSingleWindow(display1, true, 0, -5, 0, 140 - walkOffsetX, -12, withSnow);
      walkOffsetX += 8;
      if (walkOffsetX >= 140) {
        activeWindow = 1;
        isWalking = false;
        walkOffsetX = 0;
      }
    }
  } else {
    // Normaler Zustand: Tomte ist in activeWindow, das andere Fenster zeigt nur Schnee
    drawSingleWindow(display1, (activeWindow == 1), mode, lookX, lookY, posX, posY, withSnow);
    drawSingleWindow(display2, (activeWindow == 2), mode, lookX, lookY, posX, posY, withSnow);
  }
}
```

### 5. Wandern im `loop()` auslösen & Schlafmodus anpassen
* **Im `loop()` beim Positionswechsel:** Um Tomte ab und zu das Fenster wechseln zu lassen, genügt ein `if (random(0, 15) == 0 && !isWalking) { isWalking = true; walkOffsetX = 0; }`.
* **Im Schlafmodus (`SSD1306_DISPLAYOFF` / `SSD1306_DISPLAYON`):** Den Befehl zum Ein-/Ausschalten des Displays einfach für beide Objekte ausführen:
  ```cpp
  display1.ssd1306_command(SSD1306_DISPLAYOFF);
  display2.ssd1306_command(SSD1306_DISPLAYOFF);
  ```
