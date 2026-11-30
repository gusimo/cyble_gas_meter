# Hardware

## 3D-gedruckter Träger (`3d/`)

![Träger](../docs/img/traeger.png)

| Datei | Inhalt |
|---|---|
| `3d/print_test7.3mf` | druckfertige Teile **Carrier** (Trägerplatte mit Klemmen für das Spulenmodul) und **Lid** (Deckel für XIAO und optionale zweite Spule), Einheiten in mm |
| `3d/ldc_carrier_plate_v21.sc` | parametrische Quelldatei (SolidCraft), u. a. mit den Parametern `plate_L`, `plate_W`, `plate_t`, `clip_gap`, `lid_gap` |

Bauraum (3MF, beide Teile): ca. 62 × 68 × 26 mm.

**Aufbau:**

- **Trägerplatte**: Klemmen für das Spulenmodul (Modul ganz nach oben bis zum
  Anschlag schieben). Rechts eine **Nase**, die in die Halterung am Zähler
  geschoben wird, links ein **Schraubloch mit 4,5 mm** (`screw_clear_d`) für
  die Befestigung am Zähler.
- **Deckel**: nimmt den XIAO ESP32-S3 und optional eine zweite Spule auf.

> ⚠️ Die passende Befestigungsschraube (Gewinde, Länge) ist noch nicht
> ermittelt. Bekannt ist nur: Der Schaft darf höchstens 4,5 mm dick sein
> (≤ M4). Hinweise bitte per Issue.

Montage Schritt für Schritt: [Anleitung, Schritt 6](../docs/anleitung.md#6-montage-am-zähler).

**Anpassen:** Die wichtigsten Stellschrauben in der Quelldatei:

- `clip_gap`, `lid_gap`: Toleranzen für Clips und Deckel. Bei zu strammem Sitz
  um 0,1 mm erhöhen.
- `sens_off`, `sens_top`: Lage der Spule relativ zur Befestigung, um sie über
  dem Target der letzten Rolle zu zentrieren.

**Druck:** PETG, 0,2 mm Schichthöhe, 3 Wände, 20 % Infill. Stützstrukturen
nach Bedarf des Slicers.

## Elektronik

Keine eigene Platine nötig. Siehe [Schaltplan](../docs/img/schaltplan.svg)
und [Anleitung, Schritt 3](../docs/anleitung.md#3-verdrahtung).

## Lizenz

Die 3D-Modelle stehen unter
[CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/deed.de):
Du darfst sie nutzen, verändern und weitergeben, auch kommerziell, solange du
den Urheber nennst und Änderungen unter derselben Lizenz teilst.

---

<sub>🤖 Diese Seite wurde mit KI-Unterstützung erstellt. Fehler gefunden? Bitte ein Issue eröffnen. Mehr dazu im [Transparenzhinweis](../README.md#-transparenzhinweis-ki-unterstützung).</sub>
