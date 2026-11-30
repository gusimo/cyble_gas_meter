# Drittanbieter-Software und Hinweise

## Seeed_LDC1612 (Arduino-Bibliothek)

| | |
|---|---|
| Dateien | `components/seeed_ldc1612/Seeed_LDC1612.cpp`, `components/seeed_ldc1612/Seeed_LDC1612.h` |
| Herkunft | <https://github.com/Seeed-Studio/Seeed_LDC1612> |
| Stand | Commit `34a10004e1cd95a762e6f56b201fe3c0dccc6eea` (2025-01-08) |
| Urheber | © 2018 Seeed Technology Co., Ltd. (Autor laut Dateikopf: „downey“), Lizenzdatei: © 2013 Seeed Technology Inc. |
| Lizenz | MIT, vollständiger Text in [`components/seeed_ldc1612/LICENSE-Seeed_LDC1612.txt`](components/seeed_ldc1612/LICENSE-Seeed_LDC1612.txt) |
| Änderungen | **Keine.** Die Dateien sind byte-identisch mit dem Upstream-Stand (bis auf Leerraum). Die Copyright- und Lizenzhinweise in den Dateiköpfen sind unverändert erhalten. |

Die Bibliothek wird hier mitgeliefert (statt als Abhängigkeit geladen), weil
ESPHome-External-Components ihre Quelldateien im Komponentenverzeichnis
erwarten. Die MIT-Lizenz erlaubt das ausdrücklich, auch innerhalb eines
GPL-3.0-Projekts, solange Copyright-Vermerk und Lizenztext erhalten bleiben.
Das ist hier der Fall. Die Seeed-Dateien selbst bleiben MIT-lizenziert.

Der Dateikopf der Seeed-Bibliothek beschreibt sie als „Driver for DIGITAL I2C
HUMIDITY AND TEMPERATURE SENSOR“. Das ist ein Copy-&-Paste-Überbleibsel im
Original. Es handelt sich um den Treiber für den Induktiv-Sensor LDC1612. Der
Kopf bleibt trotzdem unverändert, weil Lizenzhinweise nicht angetastet werden.

## ESPHome

Die Komponente wird mit [ESPHome](https://esphome.io) gebaut, ist aber kein
Teil davon. ESPHome selbst wird nicht mitgeliefert. Es steht unter eigenen
Lizenzen (MIT/GPLv3, siehe ESPHome-Repository).

## Marken

Alle genannten Produkt- und Markennamen (u. a. „Cyble“, „BK-G4“, „Seeed“,
„XIAO“, „Grove“, „Home Assistant“, „ESPHome“, „ioBroker“, „openHAB“) gehören
ihren jeweiligen Inhabern. Sie werden nur genannt, um Kompatibilität bzw.
verwendete Bauteile zu beschreiben. Dieses Projekt steht in **keiner**
Verbindung zu diesen Inhabern und wird von ihnen weder unterstützt noch
geprüft.

---

<sub>🤖 Diese Seite wurde mit KI-Unterstützung erstellt. Fehler gefunden? Bitte ein Issue eröffnen. Mehr dazu im [Transparenzhinweis](README.md#-transparenzhinweis-ki-unterstützung).</sub>
