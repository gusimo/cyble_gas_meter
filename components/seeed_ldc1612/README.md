# ESPHome-Komponente `seeed_ldc1612`

Zählt die Umdrehungen der letzten Zählwerksrolle eines Gaszählers mit
Metall-Target. Dafür misst ein LDC1612 die Induktivitätsänderung einer Spule.
Aus den Umdrehungen wird der Zählerstand in m³.

| Datei | Inhalt | Lizenz |
|---|---|---|
| `__init__.py`, `sensor.py` | ESPHome-Konfiguration/Codegen | GPL-3.0-or-later (dieses Projekt) |
| `ldc1612_sensor.h` | Impulslogik, Hysterese, Speicherung im Flash | GPL-3.0-or-later (dieses Projekt) |
| `Seeed_LDC1612.cpp`, `Seeed_LDC1612.h` | **unveränderte** Treiberbibliothek von Seeed Studio | MIT, © Seeed Technology, siehe `LICENSE-Seeed_LDC1612.txt` |

## Konfigurationsoptionen

| Option | Standard | Bedeutung |
|---|---|---|
| `sda` | `5` | GPIO für SDA |
| `scl` | `6` | GPIO für SCL |
| `volume_per_pulse` | `0.01` | m³ pro Umdrehung (Typenschild!) |
| `threshold_high` | `12000000` | Rohwert über dieser Schwelle: Impuls |
| `threshold_low` | `10000000` | Rohwert unter dieser Schwelle: wieder scharf. Muss kleiner als `threshold_high` sein |

Dazu kommen alle üblichen
[Sensor-Optionen](https://esphome.io/components/sensor/) (`name`, `id`,
`device_class`, …).

## C++-API

- `set_total(double m3)` setzt den Zählerstand, speichert ihn und veröffentlicht ihn.
  Beispiel für die Nutzung als Home-Assistant-Aktion: `esphome/gaszaehler.yaml`.

## Hinweis zum Seeed-Treiber

Der Treiber startet den I²C-Bus in `init()` mit `Wire.begin()` ohne Pins.
Deshalb ruft die Komponente `init()` **nicht** auf, sondern startet den Bus
selbst mit den konfigurierten Pins. Aus demselben Grund darf in der YAML kein
globaler `i2c:`-Block stehen.

---

<sub>🤖 Diese Seite wurde mit KI-Unterstützung erstellt. Fehler gefunden? Bitte ein Issue eröffnen. Mehr dazu im [Transparenzhinweis](../../README.md#-transparenzhinweis-ki-unterstützung).</sub>
