# 🧬 Game of Life AMOLED

Conway's **Game of Life** für das **LilyGo T-Display-S3-AMOLED-Plus** — ein
ESP32-S3-Board mit eingebautem 1.91" AMOLED-Touchdisplay. Zellen werden per
Fingertipp direkt auf dem Bildschirm gesetzt, die Simulation per Wischgeste
gesteuert — kein zusätzliches Zubehör nötig.

Dieses Projekt ist bewusst einfach gehalten und dient als **Lehrprojekt für
einen Ganztags-Workshop für Programmier-Einsteiger** (siehe
[`doku/`](doku/) für Workshop-Materialien und [`docs/`](docs/) für die
technische Schritt-für-Schritt-Anleitung).

## Features

- Vollständige Simulation von Conway's Game of Life auf einem 67×27-Raster
  mit umlaufendem Rand (Torus) — Zellen "verschwinden" nicht am Bildrand,
  sondern erscheinen gegenüber wieder
- Touch-Steuerung: Tippen setzt/löscht einzelne Zellen, Wischgesten steuern
  Start/Pause/Zufallsbefüllung/Löschen
- BOOT-Taste als physischer Einzelschritt-Knopf (praktisch zum genauen
  Beobachten einzelner Generationswechsel)
- Anzeige von Status, Generation und Anzahl lebender Zellen
- Kompakter C++-Code (~260 Zeilen) — gut geeignet, um Grundkonzepte wie
  2D-Arrays, Zeiger, Modulo-Rechnung und die Arduino-typische
  `setup()`/`loop()`-Struktur an einem echten, lauffähigen Projekt zu zeigen

## Steuerung

| Geste | Wirkung |
|---|---|
| Tippen (pausiert) | Zelle unter dem Finger umschalten (lebendig/tot) |
| Tippen (während Simulation läuft) | pausieren |
| Wischen hoch | Simulation starten/fortsetzen |
| Wischen runter | Simulation pausieren |
| Wischen links | Spielfeld zufällig neu befüllen |
| Wischen rechts | Spielfeld löschen |
| BOOT-Taste (pausiert) | eine Generation einzeln weiterschalten |

## Hardware

| Board | Display | Eingabe |
|---|---|---|
| [LilyGo T-Display-S3-AMOLED-Plus](https://www.lilygo.cc/products/t-display-s3-amoled) | RM67162 AMOLED, 1.91", 536×240, SPI | Kapazitiver Touchscreen + BOOT-Taste |

Keine Verkabelung nötig — das Board wird per USB-C direkt an den PC
angeschlossen. Details siehe [`docs/01_hardware.md`](docs/01_hardware.md).

## Schnellstart

1. [PlatformIO](https://platformio.org/) installieren (CLI oder VS-Code-Erweiterung)
2. Repository klonen
3. Im Projektordner: `pio run -t upload`
4. Zellen antippen, dann nach oben wischen → Simulation startet

Ausführliche Anleitung inkl. Fehlerbehebung: [`docs/02_software_setup.md`](docs/02_software_setup.md)

## Projektstruktur

```
gameoflife_amoled/
├── platformio.ini          PlatformIO-Projektkonfiguration
├── src/main.cpp             Einstiegspunkt für PlatformIO (inkludiert ardu/-Code)
├── ardu/gameoflife_amoled/
│   ├── gameoflife_amoled.ino  Einstiegspunkt für Arduino IDE
│   └── main.cpp             Der eigentliche Simulations-Code
├── docs/                    Technische Anleitung (Markdown, für GitHub)
│   ├── 01_hardware.md
│   ├── 02_software_setup.md
│   ├── 03_code_walkthrough.md
│   └── 04_uebungsaufgaben.md
└── doku/                    Workshop-Materialien (Word/docx, zum Ausdrucken)
    ├── Workshopleitfaden.docx     Für die Workshopleitung: Ablauf, Didaktik
    └── Schueler_Arbeitsheft.docx  Für Teilnehmende: Anleitung zum Mitschreiben
```

## Technischer Hintergrund

Der Code kombiniert zwei Bausteine:

- **[`LilyGo_AMOLED`](https://github.com/Xinyuan-LilyGO/LilyGo-AMOLED-Series)**
  übernimmt die Display-Initialisierung und das Auslesen des Touchscreens
  (`amoled.getPoint()`, `amoled.pushColors()`).
- **`TFT_eSPI`** wird nur als Sprite/Framebuffer genutzt — das Spielfeld
  wird im Speicher gezeichnet und dann als Ganzes an den Bildschirm
  geschickt. Kein LVGL, keine grafische Oberflächen-Bibliothek — bewusst
  einfach für den Unterricht.

Details und Code-Erklärung Zeile für Zeile: [`docs/03_code_walkthrough.md`](docs/03_code_walkthrough.md)

## Lizenz

MIT License — siehe [`LICENSE`](LICENSE). Frei nutzbar für eigene
Workshops, Unterricht und Weiterentwicklung.
