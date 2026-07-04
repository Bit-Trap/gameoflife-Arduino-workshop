# 2. Programmierumgebung einrichten

> Ziel dieses Kapitels: Das Game-of-Life-Projekt auf dem eigenen Rechner
> öffnen, kompilieren ("bauen") und auf das Board übertragen ("flashen").
> Am Ende läuft die Simulation auf dem eigenen Board.

Wir verwenden **PlatformIO** als Entwicklungsumgebung. Das ist eine
Erweiterung für den kostenlosen Editor **Visual Studio Code (VS Code)** und
bei professionellen Embedded-Projekten weit verbreitet — deutlich
komfortabler als die klassische Arduino IDE, sobald ein Projekt mehr als
eine Datei hat.

## 2.1 Visual Studio Code installieren

1. [code.visualstudio.com](https://code.visualstudio.com/) öffnen
2. Installer für das eigene Betriebssystem herunterladen und ausführen
3. VS Code starten

## 2.2 PlatformIO-Erweiterung installieren

1. In VS Code links in der Seitenleiste auf das **Extensions**-Symbol
   klicken (vier Quadrate)
2. Nach `PlatformIO IDE` suchen
3. **Install** klicken
4. VS Code neu starten, wenn dazu aufgefordert

Nach dem Neustart erscheint links eine neue Ameisenkopf-Icon ("PlatformIO
Home").

## 2.3 Projekt öffnen

1. Dieses Repository herunterladen bzw. klonen (Git-Kenntnisse werden hier
   nicht vorausgesetzt — ein ZIP-Download über den grünen "Code"-Button auf
   GitHub reicht auch)
2. In VS Code: **File → Open Folder…** → den Ordner `gameoflife_amoled` (der
   die Datei `platformio.ini` enthält) auswählen
3. PlatformIO erkennt das Projekt automatisch an der `platformio.ini` und
   lädt beim ersten Öffnen im Hintergrund benötigte Bibliotheken und
   Toolchains herunter (dauert beim ersten Mal einige Minuten,
   Internetverbindung nötig)

## 2.4 COM-Port einstellen

In der Datei `platformio.ini` stehen zwei Zeilen:

```ini
monitor_port = COM3
upload_port  = COM3
```

`COM3` ist nur ein Platzhalter. Den tatsächlichen Port hast du in
[`01_hardware.md`](01_hardware.md) im Geräte-Manager herausgefunden — falls
er nicht `COM3` ist, hier anpassen (auf macOS/Linux z.B.
`/dev/tty.usbmodem1234` statt `COM3`).

## 2.5 Bauen (Compile)

Unten in VS Code befindet sich eine blaue Statusleiste mit PlatformIO-Icons.
Auf das **Häkchen-Symbol** (Build) klicken.

- Beim ersten Mal werden Bibliotheken heruntergeladen — das dauert etwas.
- Am Ende sollte `[SUCCESS]` in grün erscheinen.
- Erscheint stattdessen `[FAILED]` in rot: die Fehlermeldung darüber lesen,
  meist steht die betroffene Zeile mit im Text.

## 2.6 Hochladen (Flashen)

1. Board per USB verbunden lassen
2. Auf das **Pfeil-Symbol** (Upload) unten in der Statusleiste klicken
3. PlatformIO baut das Projekt (falls nötig) und überträgt es anschließend
   auf das Board
4. Nach `[SUCCESS]` startet das Board automatisch neu — der Startbildschirm
   "GAME OF LIFE" sollte auf dem Display erscheinen

## 2.7 Serielle Ausgabe mitlesen (optional, aber hilfreich)

Auf das **Stecker-Symbol** (Monitor) klicken, um zu sehen, was das Board
über die USB-Verbindung meldet (z.B. Statusmeldungen aus dem Code über
`Serial.println(...)`). Praktisch zum Debuggen im späteren Verlauf.

## 2.8 Alternative: Arduino IDE

Das Projekt lässt sich auch mit der klassischen **Arduino IDE** öffnen
(Datei `ardu/gameoflife_amoled/gameoflife_amoled.ino`) — für den Workshop
empfehlen wir aber PlatformIO, da dort alle Bibliotheks-Versionen automatisch
über die `platformio.ini` festgelegt sind und nichts manuell installiert
werden muss.

## 2.9 Fehlerbehebung

| Problem | Lösung |
|---|---|
| `Could not open port` beim Upload | Anderes Programm blockiert den Port (z.B. offener Serial Monitor) — schließen und erneut versuchen |
| Download der Bibliotheken hängt/schlägt fehl | Internetverbindung/Firewall prüfen, ggf. VPN kurz deaktivieren |
| `[FAILED]` beim Bauen direkt nach dem Öffnen | Meist reicht ein zweiter Versuch, nachdem alle Bibliotheken fertig heruntergeladen sind |
| Upload erfolgreich, aber Display bleibt schwarz | USB-Kabel prüfen (siehe [`01_hardware.md`](01_hardware.md)) |

## Weiter geht's

→ [`03_code_walkthrough.md`](03_code_walkthrough.md) — der C++-Code Schritt für Schritt erklärt
