# 4. Übungsaufgaben

> Nach jeder Änderung: Datei speichern, **Build** (Häkchen), **Upload**
> (Pfeil) — siehe [`02_software_setup.md`](02_software_setup.md). Ein
> Durchlauf dauert nur wenige Sekunden.

Die Aufgaben sind nach Schwierigkeit gestaffelt. Es ist völlig normal, nicht
alle zu schaffen — such dir aus, was dich interessiert. Bei allen Aufgaben
gilt: **ausprobieren, kaputt machen, Fehlermeldungen lesen** ist erlaubt und
erwünscht. Mit `Strg+Z` (bzw. Neu-Download vom Repository) lässt sich alles
rückgängig machen.

## Stufe 1 — Werte ändern (kein neuer Code)

Diese Aufgaben trainieren, den Code zu lesen und gezielt die richtige
Stelle zu finden — ohne dass du neue Zeilen schreiben musst.

1. **Andere Farbe für lebende Zellen.** Finde die Zeile
   `#define COL_ALIVE TFT_GREEN` und ändere sie z.B. zu `TFT_CYAN`,
   `TFT_YELLOW` oder `TFT_MAGENTA`.
2. **Schnellere oder langsamere Simulation.** Die Zeile
   `uint32_t stepIntervalMs = 150;` legt fest, wie viele Millisekunden
   zwischen zwei Generationen vergehen. Probiere `50` (schnell) oder `500`
   (langsam, gut zum genauen Beobachten).
3. **Dichteres oder dünneres Zufallsmuster.** In `randomizeGrid()` steht
   `uint8_t percentAlive = 30` — die Wahrscheinlichkeit in Prozent, dass
   eine Zelle beim Zufallsbefüllen (Wisch nach links) lebendig startet.
   Probiere `10` (sehr dünn) oder `60` (fast voll).
4. **Empfindlichere/unempfindlichere Wischgeste.**
   `SWIPE_THRESHOLD = 15;` — kleinere Zahl reagiert auf kürzere
   Wischbewegungen, unterscheidet dann aber schwerer zwischen Tippen und
   Wischen.
5. **Größeres oder kleineres Raster.** `CELL = 8;` — probiere `6` oder
   `12`. *Achtung:* `GRID_W`/`GRID_H` sind so berechnet, dass sie (fast)
   genau auf den Bildschirm passen (536×240 Pixel). Wenn du `CELL` änderst,
   überlege (oder rechne nach), wie `GRID_W`/`GRID_H` angepasst werden
   müssten, damit möglichst wenig Bildschirmfläche ungenutzt bleibt.

## Stufe 2 — Kleine Logikänderungen

6. **Kein umlaufender Rand mehr.** Aktuell "beißt sich das Spielfeld in den
   eigenen Schwanz" (Torus, siehe
   [`03_code_walkthrough.md`](03_code_walkthrough.md), Abschnitt 3.4).
   Ändere `countNeighbors()` so, dass Zellen außerhalb des Rasters einfach
   als "immer tot" zählen, statt auf der gegenüberliegenden Seite
   nachzuschauen. *Tipp:* statt `(x + dx + GRID_W) % GRID_W` prüfe erst,
   ob `x + dx` innerhalb von `0` bis `GRID_W - 1` liegt — wenn nicht,
   zähle für diesen Nachbarn nichts dazu.
7. **HighLife-Variante.** Eine bekannte Regel-Abwandlung: zusätzlich zur
   normalen Geburtsregel (3 Nachbarn) wird eine tote Zelle auch bei
   **genau 6** Nachbarn lebendig. Ändere die Bedingung in `stepLife()`
   entsprechend (`n == 3 || n == 6` für die Geburt) und beobachte, wie sich
   das Verhalten von Mustern ändert (HighLife ist bekannt für
   selbst-replizierende Muster).
8. **Farbe nach Alter der Zelle.** Zeichne neu geborene Zellen (in dieser
   Generation lebendig geworden) in einer anderen Farbe als "alte"
   Zellen, die schon länger leben. *Tipp:* du brauchst dafür ein
   zusätzliches Array (oder nutze `nxtGrid` vor dem Zeigertausch), um zu
   wissen, was sich seit dem letzten Schritt geändert hat.
9. **Eigenes Startmuster statt Zufall.** Ersetze den Aufruf von
   `randomizeGrid()` beim ersten Touch (`STATE_START`) durch eine Funktion,
   die ein festes Muster in die Mitte des Feldes setzt, z.B. einen
   "Glider" (eine bekannte wandernde Fünf-Zellen-Figur — im Internet als
   Koordinatenliste zu finden). *Tipp:* setze einzelne Zellen direkt mit
   `curGrid[y][x] = 1;`.

## Stufe 3 — Neue Features (mehr Code nötig)

10. **Geschwindigkeit über Wischgesten steuern.** Aktuell ist
    `stepIntervalMs` fest. Füge eine weitere Wischrichtung oder eine
    zweite Geste hinzu (z.B. Doppel-Tipp), die `stepIntervalMs` erhöht
    oder verringert (mit sinnvollen Grenzen, z.B. nicht unter 30ms und
    nicht über 1000ms).

11. **Generationsstatistik.** Zähle mit, wie oft sich das Spielfeld
    zwischen zwei Generationen *gar nicht* verändert hat (Stillstand,
    "Standstill") und zeige das in der Statusleiste an. *Tipp:* Vergleiche
    `curGrid` mit `nxtGrid`, bevor du die Zeiger tauschst — `memcmp()`
    vergleicht zwei Speicherbereiche in einem Aufruf.

12. **Highscore für längste Überlebenszeit.** Merke dir die höchste
    bisher erreichte Generation, bevor ein Zufallsmuster ausstirbt
    (alle Zellen tot). Zeige den Highscore zusätzlich zur aktuellen
    Generation an. *Hinweis:* genau wie beim Snake-Highscore bleibt der
    Wert nur gespeichert, solange das Board läuft.

## Für Schnelle: eigene Ideen

- Ein zweiter Simulationsmodus mit anderen Regeln (z.B. "Day & Night",
  eine weitere bekannte Game-of-Life-Variante mit anderen Geburts-/
  Überlebensbedingungen)
- Zellen einfärben nach Anzahl ihrer lebenden Nachbarn (Heatmap-artige
  Darstellung)
- Muster speichern/laden über die `Preferences`-Bibliothek (Flash-Speicher),
  damit ein selbst gebautes Startmuster einen Neustart übersteht
- Zoom/Verschieben des sichtbaren Ausschnitts bei einem größeren
  gedachten Spielfeld, als auf den Bildschirm passt

## Nichts geht mehr? So findest du Fehler

- **Rote Fehlermeldung beim Bauen:** Die Zeilennummer in der Meldung zeigt
  (ungefähr) die Stelle. Häufigste Ursachen: vergessenes Semikolon `;`,
  ungleiche Anzahl `{` und `}`, Tippfehler im Variablennamen.
- **Baut fehlerfrei, aber Verhalten ist falsch:** `Serial.println(...)`-
  Zeilen an der verdächtigen Stelle einfügen und im seriellen Monitor
  (siehe [`02_software_setup.md`](02_software_setup.md), Abschnitt 2.7)
  mitlesen, welche Werte die Variablen tatsächlich haben.
- Nicht weiterkommen ist okay — frag deine Workshopleitung oder deine
  Nachbarin/deinen Nachbarn. Debugging gemeinsam zu machen ist keine
  Abkürzung, sondern wie es in der echten Softwareentwicklung auch läuft.
