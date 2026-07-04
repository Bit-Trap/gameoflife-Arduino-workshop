# 1. Hardware-Installation

> Zielgruppe: Einsteiger ohne Vorerfahrung. Dieser Schritt dauert nur wenige
> Minuten — es muss **nichts verkabelt oder gelötet** werden.

## 1.1 Das Board: LilyGo T-Display-S3-AMOLED-Plus

Wir verwenden ein einziges, fertig aufgebautes Board. Es vereint alle
Bauteile, die wir brauchen, auf einer Platine:

| Bauteil | Aufgabe |
|---|---|
| **ESP32-S3** | Der Mikrocontroller — hier läuft unser Programm |
| **AMOLED-Display** (1.91", 536×240 Pixel) | Zeigt das Spielfeld an |
| **Touchscreen** | Kapazitiv, direkt über dem Display — dient zum Setzen von Zellen und für Wischgesten |
| **BOOT-Taste** (GPIO39) | Physischer Knopf — normalerweise nur zum Flashen gebraucht, in diesem Projekt zusätzlich als Einzelschritt-Taste im Spiel selbst genutzt |
| **PMIC** (Power Management) | Regelt Stromversorgung und Akku-Laden |
| **USB-C-Anschluss** | Für Stromversorgung, Programmieren und serielle Ausgabe |

Zusätzlich hat das Board einen SD-Karten-Slot, eine Echtzeituhr (RTC) und
Stemma-QT/Qwiic-Steckplätze für Sensoren — die brauchen wir für Game of
Life nicht, gut zu wissen für eigene Folgeprojekte.

**Wichtig für Teilnehmende:** Das Board ist empfindlicher als z.B. ein
Raspberry Pi in Gehäuse — bitte nur am Rand anfassen, nicht auf das Display
drücken, und beim Ablegen auf eine saubere, trockene Unterlage legen.

## 1.2 Anschließen

1. USB-C-Kabel in das Board stecken (Anschluss seitlich am Board).
2. Anderes Ende in einen freien USB-Port des PCs stecken.
3. Das Display sollte kurz aufleuchten (Bootvorgang) — falls nicht, siehe
   Fehlerbehebung unten.

Das war's. Es gibt **keine weiteren Kabel, keine Breadboard-Verdrahtung,
kein Löten**. Das Board wird ausschließlich über USB mit Strom versorgt und
programmiert.

## 1.3 Woran erkenne ich, dass der PC das Board sieht?

- **Windows:** Geräte-Manager öffnen → unter "Anschlüsse (COM & LPT)" sollte
  ein neuer Eintrag erscheinen, z.B. `USB Serial Device (COM3)`. Die
  COM-Nummer wird später beim Flashen gebraucht (siehe
  [`02_software_setup.md`](02_software_setup.md)).
- **macOS/Linux:** Im Terminal `ls /dev/tty.*` (macOS) bzw. `ls /dev/ttyACM*
  /dev/ttyUSB*` (Linux) — ein neues Gerät sollte auftauchen.

## 1.4 Fehlerbehebung

| Problem | Lösung |
|---|---|
| Display bleibt schwarz nach dem Anschließen | Anderes USB-Kabel probieren — manche Kabel können nur laden, nicht Daten übertragen ("Ladekabel"). Ein Daten-fähiges USB-C-Kabel verwenden. |
| Kein COM-Port erscheint | USB-Kabel/-Port wechseln; ggf. [CP210x/CH340-Treiber](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers) installieren (je nach Board-Revision). |
| Board reagiert gar nicht | BOOT-Taste 2 Sekunden gedrückt halten, dann USB neu einstecken. |

## Weiter geht's

→ [`02_software_setup.md`](02_software_setup.md) — Programmierumgebung einrichten
