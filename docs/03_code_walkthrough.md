# 3. Der Code — Schritt für Schritt erklärt

> Diese Anleitung setzt **keine** Programmiervorkenntnisse voraus. Jeder
> C++-Grundbegriff wird direkt am echten Code aus diesem Projekt erklärt.
> Die Datei, um die es geht:
> [`ardu/gameoflife_amoled/main.cpp`](../ardu/gameoflife_amoled/main.cpp)
> (ca. 260 Zeilen).

## 3.1 Was ist "Game of Life" eigentlich?

Bevor wir in den Code springen, kurz die Spielregeln — sie stammen vom
Mathematiker John Conway (1970) und sind bewusst simpel:

- Das Spielfeld ist ein Raster aus Zellen, jede Zelle ist entweder
  **lebendig** oder **tot**.
- Jede Zelle hat 8 Nachbarn (oben, unten, links, rechts, 4 Diagonalen).
- Bei jedem Schritt (**Generation**) gilt gleichzeitig für alle Zellen:
  - Eine lebendige Zelle mit 2 oder 3 lebendigen Nachbarn **bleibt am Leben**.
  - Eine tote Zelle mit **genau 3** lebendigen Nachbarn **wird geboren**.
  - In allen anderen Fällen ist die Zelle danach **tot** (Einsamkeit bei zu
    wenigen Nachbarn, Überbevölkerung bei zu vielen).

Aus dieser einzigen Regel entstehen erstaunlich komplexe Muster — manche
sterben sofort aus, manche pendeln zwischen zwei Zuständen ("Oszillatoren"),
manche wandern über das Feld ("Glider"). Es gibt keinen "Spieler" im
klassischen Sinne — man beobachtet, wie ein Anfangszustand sich entwickelt,
und darf ihn per Touch beeinflussen.

## 3.2 Wie ist die Datei aufgebaut?

Wie beim Snake-Projekt ist der Code in kommentierte Blöcke gegliedert:

```cpp
// ============================================================
// Spielfeld-Operationen
// ============================================================
```

Grobe Reihenfolge: **Includes** → **Konstanten & Variablen** → **Funktionen**
→ `setup()` → `loop()`. Falls dir Begriffe wie Variable, `struct`, `enum`,
`for`-Schleife oder das Arduino-Grundgerüst `setup()`/`loop()` noch nicht
vertraut sind: die Kapitel "3.2" und "3.3" von
[snake_amoled/docs/03_code_walkthrough.md](https://github.com/Bit-Trap/snake-Arduino-workshop/blob/master/docs/03_code_walkthrough.md)
erklären genau diese Grundlagen ausführlich. Hier konzentrieren wir uns auf
das, was in diesem Projekt **neu** dazukommt.

## 3.3 Das Spielfeld: ein zweidimensionales Array

```cpp
static uint8_t bufA[GRID_H][GRID_W];
static uint8_t bufB[GRID_H][GRID_W];
uint8_t (*curGrid)[GRID_W] = bufA;
uint8_t (*nxtGrid)[GRID_W] = bufB;
```

Ein Snake-Spiel braucht nur eine Liste von Koordinaten (die Schlange). Game
of Life braucht dagegen **jede einzelne Zelle** des Rasters — 67×27 = 1809
Stück. Dafür reicht ein einfaches Array (`Point snake[MAX_LEN]` aus dem
Snake-Projekt) nicht mehr aus, wir brauchen ein **zweidimensionales Array**:
`bufA[y][x]` ist die Zelle in Zeile `y`, Spalte `x`. Jede Zelle ist ein
`uint8_t` mit dem Wert `0` (tot) oder `1` (lebendig).

**Warum zwei Arrays (`bufA` und `bufB`) statt einem?** Die Game-of-Life-Regel
sagt: *alle* Zellen ändern sich gleichzeitig, basierend auf dem *alten*
Zustand. Würde man direkt in `bufA` hineinschreiben, während man es noch
ausliest, würde man mit halb-aktualisierten Nachbarn rechnen — falsches
Ergebnis. Die Lösung: `curGrid` ("current", der aktuelle Zustand) wird nur
gelesen, `nxtGrid` ("next") wird komplett neu berechnet und geschrieben.
Ist ein Schritt fertig, tauschen die beiden Zeiger einfach die Rollen:

```cpp
auto tmp = curGrid;
curGrid = nxtGrid;
nxtGrid = tmp;
```

Das nennt man **Double Buffering** — genau dasselbe Prinzip wie beim
Framebuffer für die Bildschirmausgabe (siehe 3.6), nur hier für die
Spiellogik statt für die Grafik. Wichtig: `curGrid` und `nxtGrid` sind
**Zeiger** (`uint8_t (*curGrid)[GRID_W]`) — beim Tausch werden nicht die
1809 Werte kopiert, sondern nur die beiden Adressen vertauscht. Das ist
extrem schnell.

## 3.4 Nachbarn zählen — und der Rand-Trick mit Modulo

```cpp
uint8_t countNeighbors(int16_t x, int16_t y) {
    uint8_t n = 0;
    for (int8_t dy = -1; dy <= 1; dy++) {
        for (int8_t dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue;
            int16_t nx = (x + dx + GRID_W) % GRID_W;
            int16_t ny = (y + dy + GRID_H) % GRID_H;
            n += curGrid[ny][nx];
        }
    }
    return n;
}
```

Zwei ineinander verschachtelte `for`-Schleifen laufen über `dx` und `dy`,
jeweils von `-1` bis `1` — das ergibt alle 9 Kombinationen (die Zelle selbst
und ihre 8 Nachbarn). `if (dx == 0 && dy == 0) continue;` überspringt die
Zelle selbst (`continue` bedeutet: diesen Schleifendurchlauf sofort beenden
und mit dem nächsten weitermachen, ohne den Rest des Blocks auszuführen).

**Was ist am rechten Bildschirmrand (`x == GRID_W - 1`) rechts davon?** In
diesem Projekt: die linke Spalte — das Feld ist ein **Torus** (wie ein
Donut), es gibt keine Wand. Berechnet wird das mit dem
**Modulo-Operator** `%`, der den *Rest einer Ganzzahldivision* liefert:

```cpp
int16_t nx = (x + dx + GRID_W) % GRID_W;
```

Ist `x + dx` z.B. `-1` (linker Nachbar von Spalte 0), ergibt `-1 + GRID_W`
einen Wert knapp unter `GRID_W`, und `% GRID_W` "faltet" alles zuverlässig
in den gültigen Bereich `0` bis `GRID_W - 1` zurück — egal ob der Wert vorher
zu klein oder zu groß war. Das `+ GRID_W` vor dem Modulo ist nötig, weil in
C++ der Rest bei negativen Zahlen sonst selbst negativ werden kann.

## 3.5 Eine Generation berechnen

```cpp
void stepLife() {
    for (uint16_t y = 0; y < GRID_H; y++) {
        for (uint16_t x = 0; x < GRID_W; x++) {
            uint8_t n = countNeighbors(x, y);
            uint8_t alive = curGrid[y][x];
            nxtGrid[y][x] = (alive && (n == 2 || n == 3)) || (!alive && n == 3) ? 1 : 0;
        }
    }
    ...
}
```

Für jede Zelle des Rasters: Nachbarn zählen, dann die Game-of-Life-Regel aus
3.1 direkt als ein einziger logischer Ausdruck anwenden. `? 1 : 0` ist der
schon aus dem Snake-Walkthrough bekannte Kurz-`if` (*ternärer Operator*):
"wenn die Bedingung davor wahr ist, dann `1`, sonst `0`".

## 3.6 Touch: Tippen vs. Wischen unterscheiden

Wie im Snake-Projekt wird der Touch-Zustand über zwei Zeitpunkte verglichen
(Auflegen, Abheben) — siehe
[snake_amoled/docs/03_code_walkthrough.md, Abschnitt "handleTouch()"](https://github.com/Bit-Trap/snake-Arduino-workshop/blob/master/docs/03_code_walkthrough.md)
für die Grundtechnik. Neu in diesem Projekt: es wird nicht nur *eine*
Wischrichtung erkannt, sondern zusätzlich zwischen **Tipp** (kaum Bewegung)
und **Wisch** (Bewegung über `SWIPE_THRESHOLD`) unterschieden:

```cpp
bool isSwipe = (abs(dx) >= SWIPE_THRESHOLD || abs(dy) >= SWIPE_THRESHOLD);
```

- **Tipp** während die Simulation pausiert ist → `toggleCell()` schaltet
  genau die Zelle unter dem Finger um.
- **Tipp** während die Simulation läuft → pausieren (kein versehentliches
  Zellen-Verändern mitten in der laufenden Berechnung).
- **Wisch hoch/runter** → Simulation starten/pausieren.
- **Wisch links/rechts** → Zufallsbefüllung/Löschen.

## 3.7 `toggleCell()` — eine Zelle mit einer einzigen Bit-Operation umschalten

```cpp
void toggleCell(int16_t gx, int16_t gy) {
    curGrid[gy][gx] ^= 1;
    dirty = true;
}
```

`^=` ist der Operator für **XOR** (exklusives Oder), hier angewendet auf
einen einzelnen Wert: `wert ^= 1` kehrt zwischen `0` und `1` um — ist der
Wert `0`, wird er `1`, ist er `1`, wird er `0`. Kompakter als
`if (wert == 0) wert = 1; else wert = 0;`, macht aber genau dasselbe.

## 3.8 Von Bildschirm-Pixeln zu Gitter-Koordinaten

```cpp
bool screenToGrid(int16_t sx, int16_t sy, int16_t *gx, int16_t *gy) {
    if (sy < OFFSET_Y) return false;
    int16_t x = (sx - OFFSET_X) / CELL;
    int16_t y = (sy - OFFSET_Y) / CELL;
    if (x < 0 || x >= GRID_W || y < 0 || y >= GRID_H) return false;
    *gx = x;
    *gy = y;
    return true;
}
```

Der Touchscreen liefert Pixel-Koordinaten (0 bis 535 horizontal), das
Spielfeld rechnet aber in Gitter-Zellen (0 bis `GRID_W - 1`). Die
Ganzzahl-Division `/ CELL` rundet dabei automatisch ab — Pixel 0 bis 7
landen alle in Zelle 0, Pixel 8 bis 15 in Zelle 1, usw. (bei `CELL = 8`).

**Neu hier:** die Parameter `int16_t *gx, int16_t *gy` sind **Zeiger**
(`*`). Eine Funktion kann in C++ normalerweise nur einen einzigen Wert
`return`-en — hier werden aber *zwei* Ergebnisse gebraucht (x- und
y-Koordinate) *und* ein Erfolg/Misserfolg (`true`/`false`, falls außerhalb
des Spielfelds getippt wurde). Lösung: `gx`/`gy` sind Adressen von
Variablen im aufrufenden Code, und die Funktion schreibt ihre Ergebnisse
direkt dorthin (`*gx = x;` bedeutet "an der Adresse, auf die `gx` zeigt,
den Wert `x` ablegen"). Aufgerufen wird das so:

```cpp
int16_t gx, gy;
if (screenToGrid(touchLastX, touchLastY, &gx, &gy)) toggleCell(gx, gy);
```

`&gx` bedeutet "die Adresse von `gx`" — genau das, was `screenToGrid` als
Zeiger erwartet.

## 3.9 Die BOOT-Taste als Einzelschritt-Knopf

```cpp
static const uint8_t PIN_BOOT = 39;
...
pinMode(PIN_BOOT, INPUT_PULLUP);
...
void handleBootButton() {
    bool pressed = (digitalRead(PIN_BOOT) == LOW);
    uint32_t now = millis();
    if (pressed && !lastBootPressed && (now - lastBootMs) >= BOOT_DEBOUNCE_MS) {
        lastBootMs = now;
        if (state != STATE_RUNNING) {
            stepLife();
        }
    }
    lastBootPressed = pressed;
}
```

Die BOOT-Taste ist ein ganz normaler physischer Taster, der beim Drücken
den Pin gegen Masse schaltet (deshalb `== LOW`, nicht `HIGH`).
`INPUT_PULLUP` sorgt dafür, dass der Pin im *unge*drückten Zustand sauber
auf `HIGH` liegt, statt "in der Luft zu hängen".

`lastBootPressed` merkt sich, ob die Taste im *letzten* Durchlauf von
`loop()` schon gedrückt war — genau dasselbe Prinzip wie `wasTouched` beim
Touchscreen (siehe Snake-Walkthrough): so wird nur der **Moment des
Drückens** erkannt (`pressed && !lastBootPressed`), nicht jeder einzelne
`loop()`-Durchlauf, in dem die Taste zufällig noch gehalten wird.

`BOOT_DEBOUNCE_MS` (200 ms) ist eine zusätzliche Sperrzeit gegen
**Kontaktprellen** ("debounce") — ein mechanischer Taster erzeugt beim
Drücken oft mehrere sehr kurze elektrische Impulse statt eines sauberen
Signals, was ohne diese Sperre zu mehreren ungewollten Einzelschritten
auf einmal führen könnte.

## 3.10 Der Weg der Daten: von der Berührung bis zum Bild

```
loop() wird aufgerufen
   │
   ├─► handleTouch()       erkennt Tipp/Wisch, schaltet Zellen um oder
   │                        wechselt den Zustand (LAUF/PAUSE/Zufall/Löschen)
   ├─► handleBootButton()   Einzelschritt bei Tastendruck (nur im Pause-Modus)
   │
   ├─► falls LAUF, alle 150ms (stepIntervalMs):
   │      stepLife()        berechnet die naechste Generation komplett neu
   │
   ├─► falls sich etwas geaendert hat (dirty == true):
   │      drawPlaying()     zeichnet das *gesamte* Spielfeld neu — nur in
   │                        den Speicher (Sprite), noch nicht sichtbar!
   │      flush()           schickt den Speicherbereich an das Display
   │
   └─► delay(5)  kurze Pause, dann von vorn
```

Das Framebuffer-Prinzip (`spr`/`flush()`) ist identisch zum Snake-Projekt —
siehe dort Abschnitt "Warum erst in den Speicher zeichnen und dann erst
anzeigen?" für die ausführliche Erklärung. Neu ist hier nur die
`dirty`-Variable: statt wie bei Snake in *jedem* Simulationsschritt neu zu
zeichnen, wird hier nur dann neu gezeichnet, wenn sich tatsächlich etwas
geändert hat (Simulationsschritt, Zelle angetippt, Zustand gewechselt) —
das spart unnötige Zeichenoperationen, während man z.B. nur pausiert
dasitzt und nichts tut.

## 3.11 `drawPlaying()` und die Statusleiste

```cpp
String line = String(stateLabel) + "  Gen:" + String(generation) + "  Leben:" + String(countAlive());
spr.drawString(line, 6, OFFSET_Y / 2, 2);
```

`countAlive()` zählt bei jedem Zeichnen einfach alle 1809 Zellen durch und
summiert die lebendigen — bei einer Rasterlogik dieser Größe ist das für
den Mikrocontroller trivial schnell, ein eigener "mitgezählter" Zähler wäre
hier unnötige zusätzliche Komplexität. `String(...)` wandelt Zahlen in Text
um, `+` verkettet mehrere Textstücke zu einer Zeile — das Ergebnis ist z.B.
`"LAUF  Gen:42  Leben:317"`.

## 3.12 Zusammenfassung: was ist neu gegenüber Snake?

| Konzept | Kurz erklärt |
|---|---|
| 2D-Array `grid[y][x]` | Rasterförmige Daten statt einer linearen Liste |
| Zwei Puffer + Zeigertausch | "Alle Zellen gleichzeitig" korrekt berechnen (Double Buffering für Logik, nicht nur Grafik) |
| Modulo `%` | Rand-Koordinaten "falten" für einen umlaufenden Rand (Torus) |
| `^=` (XOR) | Wert kompakt zwischen 0 und 1 umschalten |
| Zeiger-Parameter (`int16_t *gx`) | Eine Funktion liefert mehrere Ergebnisse gleichzeitig zurück |
| `INPUT_PULLUP` + Entprellen | Physischen Taster sauber und ohne Mehrfachauslösung auswerten |
| `dirty`-Flag | Nur neu zeichnen, wenn sich wirklich etwas geändert hat |

## Weiter geht's

→ [`04_uebungsaufgaben.md`](04_uebungsaufgaben.md) — jetzt selbst Hand anlegen
