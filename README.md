# Gaszähler-Leser für Zähler mit Cyble-Target – für ca. 25 €

**Open-Source-Lösung zum Auslesen eines Balgengaszählers (z. B. BK-G4 Ac) mit
Metall-Target auf der letzten Zählwerksrolle. Für Home Assistant, ioBroker,
openHAB & Co.**

Ein induktiver Sensor (LDC1612) zählt berührungslos die Umdrehungen der
letzten Zählwerksrolle. Ein ESP32-S3 mit [ESPHome](https://esphome.io)
macht daraus einen Zählerstand in m³ und meldet ihn per WLAN. Am Zähler wird
nichts geöffnet, verändert oder angebohrt.

![Schaltplan: XIAO ESP32-S3 an Grove LDC1612](docs/img/schaltplan.svg)

> ⚠️ **Inoffizielles Community-Projekt.** Es steht in keiner Verbindung zu
> Zählerherstellern, Messstellenbetreibern oder Inhabern der genannten Marken.
> Die Messwerte sind **nicht geeicht** und nicht für Abrechnungen gedacht.
> Bitte lies vor dem Nachbau [Rechtliches & Sicherheit](docs/rechtliches.md).

---

## Warum dieses Projekt?

Früher war das herrlich unspektakulär: ein Reed-Kontakt, ein Magnet in der
letzten Ziffernrolle, ein Mikrocontroller. Fertig war die digitale
Verbrauchserfassung. Kostenpunkt: ein paar Euro und ein Nachmittag.

Bei neueren Zählern wie dem BK-G4 Ac wäre das offenbar zu einfach gewesen. Statt
eines Magneten gibt es dort ein Metall-Target für die
**Cyble-Schnittstelle**. Das klingt nach Hightech. Für viele
Heimautomatisierer heißt es aber vor allem: spezieller Adapter, proprietäres
Ökosystem und, je nach Lösung und Händler, **um die 90 € Aufpreis**. Und
das nur, um wieder an Daten zu kommen, die ohnehin vorne auf dem Zählwerk
stehen.

Man kann das „modern“ nennen. Man kann auch sagen: Die Hightech spürt man vor
allem an der Kasse. 🙃

Dieses Projekt holt die Daten für **rund 25 € Material** heraus, mit offener
Hard- und Software, die jeder nachbauen, verstehen und verbessern kann.

Wer seinen Verbrauch in Echtzeit sieht, heizt bewusster, findet
Einsparpotenzial und hat seine Energiekosten im Blick. **Transparenz über den
eigenen Verbrauch sollte kein kostenpflichtiges Zubehör sein.**

> Das Projekt ist eine Alternative, kein Nachbau. Es nutzt kein
> fremdes Protokoll, keine fremde Firmware und keine fremden Unterlagen. Es
> nutzt Physik: Metall verändert die Induktivität einer Spule. Mehr nicht.

## So funktioniert es

```mermaid
flowchart LR
    A["Zählwerksrolle<br/>mit Metall-Target"] -- "Wirbelströme<br/>(berührungslos)" --> B["Spule"]
    B --> C["LDC1612<br/>misst Resonanzfrequenz"]
    C -- I²C --> D["XIAO ESP32-S3<br/>ESPHome"]
    D -- "WLAN / API" --> E["Home Assistant<br/>Energie-Dashboard"]
```

1. Die letzte Rolle des Zählwerks trägt ein halbkreisförmiges Metall-Target.
   Eine Umdrehung entspricht einem festen Volumen, meist **0,01 m³** (siehe
   Typenschild).
2. Der LDC1612 betreibt die Spule als Schwingkreis. Kommt das Metall in die
   Nähe der Spule, ändert sich die Induktivität und damit der Rohwert.
3. Die Firmware erkennt mit einer **Hysterese** (zwei Schwellwerte) genau einen
   Impuls pro Umdrehung. Bei jedem Impuls addiert sie `volume_per_pulse` zum
   Zählerstand.
4. Der Stand wird im Flash gespeichert, übersteht also Neustarts. Home
   Assistant bekommt ihn als `device_class: gas` / `total_increasing`, passend
   fürs Energie-Dashboard.

## Was du brauchst (ca. 25 €)

| Bauteil | Hinweis | ca. Preis* |
|---|---|---|
| Seeed Studio **XIAO ESP32-S3** (Art.-Nr. 113991114) | WLAN, USB-C, sehr klein | 8–14 € |
| Seeed Studio **Grove – 2-Channel Inductive Sensor (LDC1612)** (Art.-Nr. 101020599) | inkl. Spule, I²C-Pull-ups schon auf dem Modul | 10–13 € |
| Grove-Kabel oder 4 Litzen | Grove auf Buchsenleiste oder anlöten | 1–2 € |
| 3D-gedruckter Träger | [`hardware/3d/`](hardware/3d/), PETG empfohlen | ~1 € Filament |
| USB-C-Kabel + 5-V-Netzteil | meist vorhanden | – |

\* Richtwerte, Stand Ende 2026. Preise schwanken je nach Händler.

## Schnellstart

1. **Träger drucken**: [`hardware/3d/`](hardware/3d/)
2. **Verdrahten**: 4 Leitungen, keine weiteren Bauteile ([Schaltplan](docs/anleitung.md#3-verdrahtung))

   | XIAO ESP32-S3 | Grove LDC1612 |
   |---|---|
   | 3V3 | VCC |
   | GND | GND |
   | D4 (GPIO5) | SDA |
   | D5 (GPIO6) | SCL |

3. **Flashen**: [`esphome/gaszaehler.yaml`](esphome/gaszaehler.yaml) in ESPHome übernehmen und Secrets eintragen.
4. **Kalibrieren**: Rohwerte im Log beobachten und Schwellen setzen ([Kalibrierung](docs/kalibrierung.md))
5. **Zählerstand setzen**: einmalig den echten Stand vom Zählwerk übernehmen.
6. **Energie-Dashboard**: Sensor „Gaszähler Stand“ als Gasquelle hinzufügen.

👉 **Die ausführliche Schritt-für-Schritt-Anleitung steht in [`docs/anleitung.md`](docs/anleitung.md).**

## Dokumentation

| Dokument | Inhalt |
|---|---|
| [Anleitung](docs/anleitung.md) | Druck, Verdrahtung, Flashen, Montage, Home Assistant |
| [Kalibrierung](docs/kalibrierung.md) | Schwellwerte richtig einstellen |
| [Fehlersuche](docs/fehlersuche.md) | I²C-Fehler, Doppelzählungen, keine Impulse |
| [Rechtliches & Sicherheit](docs/rechtliches.md) | Was erlaubt ist, was du lassen solltest |
| [Komponente](components/seeed_ldc1612/README.md) | Optionen und Interna der ESPHome-Komponente |

## Kompatibilität

| Zähler | Status |
|---|---|
| BK-G4 Ac (Cyble-Target, 0,01 m³/U) | ✅ getestet (Prototyp des Autors) |
| andere Balgengaszähler mit Metall-Target auf der letzten Rolle | 🤔 sehr wahrscheinlich, bitte berichten |
| Zähler mit Magnet in der letzten Rolle | ➖ geht auch, aber dafür reicht ein Reed-Kontakt oder Hall-Sensor |

Du hast es an einem anderen Zähler zum Laufen gebracht? Dann eröffne bitte ein
Issue oder einen Pull Request mit Zählertyp, Schwellwerten und gern einem Foto.
Fotos bitte ohne Zählernummer.

## Mitmachen

Verbesserungen sind willkommen, siehe [CONTRIBUTING.md](CONTRIBUTING.md).
Ideen für die Zukunft:

- passende Befestigungsschraube ermitteln (Gewinde, Länge)
- Auswertung der optionalen zweiten Spule (Kanal CH1)
- Rohwert als eigener Diagnose-Sensor in Home Assistant
- automatische Kalibrierung (Min/Max lernen)
- Durchfluss-Sensor (m³/h)
- Variante für ESP-IDF statt Arduino
- Ein besseres Gehäuse von einem talentierteren Designer

## 🤖 Transparenzhinweis: KI-Unterstützung

Diese Dokumentation (README, Anleitungen, Schaltplan-Grafik, Rechtshinweise)
wurde **mit Unterstützung von KI** erstellt, mit Claude von Anthropic. Grundlage
waren die Notizen, der Prototyp und der Code des Autors. Auch einzelne
Verbesserungen an der ESPHome-Komponente (z. B. das Setzen des Zählerstands)
sind KI-gestützt entstanden.

KI kann Fehler machen. Wenn dir etwas falsch, unklar oder
widersprüchlich vorkommt, eröffne bitte ein Issue. Die Rechtshinweise sind
keine Rechtsberatung.

## Lizenz

| Teil | Lizenz |
|---|---|
| eigener Code (ESPHome-Komponente, YAML) | [GPL-3.0-or-later](LICENSE) |
| Seeed_LDC1612-Treiber (`components/seeed_ldc1612/Seeed_LDC1612.*`) | MIT, © Seeed Technology Co., Ltd., unverändert übernommen, siehe [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) |
| Doku, Schaltplan, Bilder (`docs/`), 3D-Modelle (`hardware/`) | [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/deed.de) |

Kurz gesagt: Du darfst alles nutzen, verändern, weitergeben und auch
verkaufen. Wer eine veränderte Version weitergibt, muss sie aber wieder offen
und unter derselben Lizenz teilen. So bleibt das Projekt dauerhaft offen.

Die MIT-lizenzierten Seeed-Dateien dürfen in einem GPL-Projekt mitgeliefert
werden, weil MIT mit der GPL verträglich ist. Ihr Copyright-Vermerk und ihre
Lizenz bleiben erhalten.

Alle genannten Marken gehören ihren jeweiligen Inhabern. Sie werden nur
genannt, um die Kompatibilität zu beschreiben.
