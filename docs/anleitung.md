# Schritt-für-Schritt-Anleitung

Diese Anleitung führt dich vom Bauteile-Paket bis zum Gasverbrauch im
Energie-Dashboard von Home Assistant. Rechne mit **1–2 Stunden** plus
Druckzeit. Löten ist nicht zwingend nötig.

> Bevor du loslegst, lies bitte kurz [Rechtliches & Sicherheit](rechtliches.md).
> Die wichtigste Regel: **Am Zähler wird nichts geöffnet, gebohrt oder
> verbogen. Plomben bleiben, wo sie sind.** Befestigt wird nur an den
> vorhandenen Halterungen, notfalls mit rückstandsfreiem Klebeband.

---

## Inhalt

1. [Vorbereitung](#1-vorbereitung)
2. [Träger drucken](#2-träger-drucken)
3. [Verdrahtung](#3-verdrahtung)
4. [Firmware mit ESPHome flashen](#4-firmware-mit-esphome-flashen)
5. [Erster Test: Sensor wird erkannt?](#5-erster-test-sensor-wird-erkannt)
6. [Montage am Zähler](#6-montage-am-zähler)
7. [Kalibrierung](#7-kalibrierung)
8. [Zählerstand übernehmen](#8-zählerstand-übernehmen)
9. [Home Assistant: Energie-Dashboard](#9-home-assistant-energie-dashboard)
10. [Andere Systeme (ioBroker, openHAB, MQTT)](#10-andere-systeme-iobroker-openhab-mqtt)

---

## 1. Vorbereitung

**Bauteile** (Details und Preise in der [README](../README.md#was-du-brauchst-ca-25-)):

- Seeed Studio XIAO ESP32-S3
- Seeed Studio Grove – 2-Channel Inductive Sensor (LDC1612) mit Spule
- Grove-Kabel oder 4 Litzen
- 3D-gedruckter Träger
- USB-C-Kabel und 5-V-Netzteil

**Software:**

- Home Assistant mit dem **ESPHome-Add-on**, *oder* ESPHome auf dem
  PC (`pip install esphome`)
- Ein Browser mit WebSerial (Chrome/Edge) für das erste Flashen

**Zähler prüfen:** Schau auf das Typenschild bzw. das Zählwerk:

- Steht dort ein Impulswert wie **„1 Imp ≙ 0,01 m³“**? Den brauchst du für
  `volume_per_pulse`.
- Hat die **letzte (rote) Rolle** eine halbseitige metallische Fläche bzw.
  einen Hinweis auf eine Cyble-Schnittstelle? Dann passt dieses Projekt.

## 2. Träger drucken

Die Dateien liegen in [`hardware/3d/`](../hardware/3d/):

| Datei | Zweck |
|---|---|
| `print_test7.3mf` | druckfertig, Teile „Carrier“ (Träger) und „Lid“ (Deckel) |
| `ldc_carrier_plate_v21.sc` | parametrische Quelldatei (SolidCraft) zum Anpassen |

![3D-Träger](img/traeger.png)

**Druckempfehlung:**

- Material: **PETG** (formstabiler und wärmefester als PLA, Kellerräume sind oft feucht)
- Schichthöhe 0,2 mm, 3 Wandlinien, 20 % Infill
- Schnapphaken und Clips nicht zu dicht drucken. Wenn sie brechen, die Toleranz
  (`clip_gap`) in der Quelldatei erhöhen.

Die Trägerplatte nimmt das Spulenmodul auf, der Deckel den XIAO. Die Platte sorgt dafür,
dass die Spule in **konstantem Abstand** direkt vor der letzten Zählwerksrolle
sitzt. Das ist der wichtigste Faktor für ein sauberes Signal.

## 3. Verdrahtung

![Schaltplan](img/schaltplan.svg)

| XIAO ESP32-S3 | Grove-Kabel | Grove LDC1612 |
|---|---|---|
| 3V3 | rot | VCC |
| GND | schwarz | GND |
| D4 (GPIO5) | weiß | SDA |
| D5 (GPIO6) | gelb | SCL |

Die Spule wird an Kanal **CH0** der LDC1612-Platine angeschlossen. Der
Seeed-Treiber ist auf die Parameter seiner Beispielspule (20 Windungen)
eingestellt. Mit einer anderen Spule kann sich der Rohwertbereich verschieben,
was die Kalibrierung aber ausgleicht.

**Brauche ich Pull-up-Widerstände?** Nein. I²C-Leitungen brauchen zwar
Pull-ups (typisch 4,7 kΩ nach 3,3 V), weil die Geräte die Leitungen nur nach
GND ziehen (Open-Drain). Das **Grove-Modul hat diese Pull-ups aber schon auf
der Platine**. Zusätzliche Widerstände würden parallel liegen, den
Gesamtwiderstand verkleinern und den Bus unnötig belasten. Also: weglassen.

**Warum genau GPIO5/GPIO6?** Der ESP32-S3 kann I²C auf fast jeden GPIO legen.
D4/D5 sind aber die von Seeed vorgesehenen I²C-Pins des XIAO. Damit passt der
Aufbau zu den meisten Beispielen, und die anderen Pins bleiben für
Erweiterungen frei (Status-LED, Taster, …).

> 💡 Halte die Leitungen kurz (< 20 cm). Der Bus läuft bewusst nur mit
> 100 kHz, damit er auch bei etwas längeren Kabeln stabil bleibt.

## 4. Firmware mit ESPHome flashen

### 4.1 Konfiguration anlegen

**Mit dem ESPHome-Add-on in Home Assistant:**

1. ESPHome öffnen → **+ New Device** → Namen `gaszaehler` vergeben →
   „ESP32-S3“ wählen. Den angezeigten **Encryption Key** notieren.
2. Das neue Gerät **bearbeiten**, den Inhalt komplett durch
   [`esphome/gaszaehler.yaml`](../esphome/gaszaehler.yaml) ersetzen.
3. In der Zeile `source: github://DEIN-GITHUB-NAME/gaszaehler-ldc1612@main`
   den Pfad auf dieses Repository setzen.
4. Oben rechts unter **Secrets** die Werte aus
   [`esphome/secrets.yaml.example`](../esphome/secrets.yaml.example) ergänzen
   (WLAN, `api_encryption_key`, `fallback_ap_password`).

**Mit ESPHome auf dem PC:**

```bash
git clone https://github.com/DEIN-GITHUB-NAME/gaszaehler-ldc1612.git
cd gaszaehler-ldc1612/esphome
cp secrets.yaml.example secrets.yaml   # und Werte eintragen
# Für lokale Entwicklung in gaszaehler.yaml die "local"-Quelle aktivieren
esphome run gaszaehler.yaml
```

Einen eigenen API-Schlüssel erzeugst du mit `openssl rand -base64 32`.

### 4.2 Erstes Flashen

Den XIAO per USB-C anschließen und **Install → Plug into this computer**
wählen (bzw. `esphome run`). Wird der XIAO nicht erkannt: **BOOT**-Taste
gedrückt halten, kurz **RESET** drücken, BOOT loslassen. Danach ist er im
Bootloader-Modus.

Alle weiteren Updates laufen per WLAN (OTA).

## 5. Erster Test: Sensor wird erkannt?

Öffne die **Logs**. Bei korrekter Verdrahtung siehst du:

```
[I][ldc1612]: LDC1612 konfiguriert (Versuch 1/5).
[I][ldc1612]: LDC1612 erfolgreich konfiguriert. Aktueller Stand: 0.00 m3
[D][ldc1612]: Rohwert: 43353120 (metal_detected=false, low=43400000, high=43450000)
```

Halte testweise einen Schlüssel oder eine Münze vor die Spule. Der Rohwert
muss deutlich **steigen**. Wenn ja, funktioniert die Hardware. 🎉

Siehst du stattdessen `LDC1612 antwortet nicht` oder `can't detect coil`, geht es in der
[Fehlersuche](fehlersuche.md) weiter.

## 6. Montage am Zähler

Das 3D-Modell besteht aus zwei Teilen:

| Teil | trägt |
|---|---|
| **Trägerplatte** | das Spulenmodul (Grove LDC1612 mit Spule), wird am Zähler befestigt |
| **Deckel** | den XIAO ESP32-S3 und optional eine zweite Spule |

### 6.1 Spulenmodul in die Trägerplatte einclipsen

1. Das Spulenmodul in die Klemmen der Trägerplatte drücken, bis es einrastet.
2. Das Modul **ganz nach oben schieben, bis es oben anschlägt**. Nur dann
   sitzt die Spule an der richtigen Stelle vor der letzten Zählwerksrolle.

### 6.2 Trägerplatte am Zähler befestigen

1. Die Trägerplatte mit der **Nase rechts** in die dafür vorgesehene Halterung
   am Zähler schieben.
2. **Links** die Platte mit **einer Schraube** in der vorhandenen Befestigung des
   Zählers sichern. Die Schraube nur **vorsichtig und handfest** anziehen.
   Kein neues Gewinde schneiden, nicht mit Gewalt eindrehen. Am Zähler darf
   nichts beschädigt werden.
   - Das Durchgangsloch in der Platte hat **4,5 mm** Durchmesser. Die Schraube
     darf also höchstens M4 sein.
   - ⚠️ *Gewindetyp und Länge sind noch nicht verifiziert. Wer die passende
     Schraube für seinen Zähler gefunden hat: bitte per Issue melden!*
3. **Notlösung ohne Schraube:** Die linke Seite mit **rückstandsfrei
   ablösbarem Klebeband** (z. B. Malerkrepp) am Gehäuse fixieren. Nie über
   Plomben, Eichmarken, das Typenschild oder das Sichtfenster des Zählwerks
   kleben.

### 6.3 Deckel mit ESP32 aufsetzen

1. Den XIAO ESP32-S3 in den Deckel setzen. Eine optionale zweite Spule kann
   ebenfalls im Deckel untergebracht werden. Die Firmware wertet derzeit nur
   Kanal CH0 aus.
2. Die Verbindungskabel zum Spulenmodul ohne Zug verlegen und den Deckel
   auf die Trägerplatte setzen.

### 6.4 Kabel und Netzteil

1. Das USB-Kabel zugentlastet verlegen. Es darf nicht am Träger ziehen und
   nicht über Gasleitungen gespannt sein.
2. Das Netzteil in eine Steckdose **außerhalb** der unmittelbaren Zählerumgebung
   stecken, wenn das möglich ist.

> 📸 Tipp für die Doku: Mach ein Foto deiner Montage, aber **ohne lesbare
> Zählernummer**, falls du es in einem Issue teilen möchtest.

## 7. Kalibrierung

Jeder Aufbau hat leicht andere Rohwerte (Abstand, Spulenlage, Temperatur).
Deshalb müssen `threshold_low` und `threshold_high` einmal eingestellt werden.

Kurzfassung:

1. Gas verbrauchen (Heizung oder Warmwasser an) und im Log 2–3 komplette
   Umdrehungen der letzten Rolle beobachten.
2. **Ruhewert** (Metall weg) und **Spitzenwert** (Metall an der Spule) notieren.
3. `threshold_high ≈ Ruhe + 70 % der Differenz`,
   `threshold_low ≈ Ruhe + 30 % der Differenz`.

Ausführlich mit Rechenbeispiel: **[Kalibrierung](kalibrierung.md)**.

## 8. Zählerstand übernehmen

Der Sensor zählt ab dem Stand, der im Flash gespeichert ist (anfangs `0`). Damit
Home Assistant den **echten Zählerstand** anzeigt, setzt du ihn einmalig:

1. Home Assistant → **Entwicklerwerkzeuge → Aktionen**
2. Aktion **`ESPHome: gaszaehler_set_gas_meter_reading`** wählen
3. Als `value` den aktuellen Stand vom Zählwerk eintragen, z. B. `12345.67`
4. **Aktion ausführen**

```yaml
action: esphome.gaszaehler_set_gas_meter_reading
data:
  value: 12345.67
```

> Taucht die Aktion nicht auf? Sie wird *vom Gerät angeboten* und erscheint,
> sobald Home Assistant sich nach dem Flashen neu mit dem Gerät verbunden hat.
> Notfalls die ESPHome-Integration neu laden oder Home Assistant neu starten.

Vergleiche den Stand gelegentlich mit dem Zählwerk. Kleine Abweichungen
(z. B. durch Stromausfälle während einer Umdrehung) kannst du jederzeit so
korrigieren.

## 9. Home Assistant: Energie-Dashboard

1. **Einstellungen → Dashboards → Energie**
2. Unter **Gasverbrauch** → **Gasquelle hinzufügen**
3. Den Sensor **„Gaszähler Stand“** wählen
4. Optional einen Preis pro m³ eintragen

Tipp: Gasversorger rechnen in **kWh** ab. Die Umrechnung lautet
`kWh = m³ × Brennwert × Zustandszahl`. Beide Werte stehen auf deiner
Gasrechnung, typisch sind ca. 10–11,5 kWh/m³. Für einen kWh-Sensor kannst du
einen Template-Sensor anlegen:

```yaml
template:
  - sensor:
      - name: "Gas Energie"
        unit_of_measurement: "kWh"
        device_class: energy
        state_class: total_increasing
        # Brennwert und Zustandszahl von deiner Gasrechnung eintragen
        state: >
          {{ (states('sensor.gaszahler_gaszahler_stand') | float(0)
              * 11.2 * 0.95) | round(2) }}
```

Den Entitätsnamen bitte an deinen anpassen (Einstellungen → Entitäten).

## 10. Andere Systeme (ioBroker, openHAB, MQTT)

ESPHome spricht nicht nur die Home-Assistant-API:

- **ioBroker**: Adapter „ESPHome“ installieren, Gerät per IP und API-Key
  hinzufügen.
- **openHAB**: Binding „ESPHome Native API“ (Community-Marketplace) nutzen,
  oder MQTT (s. u.).
- **MQTT** (universell): in der YAML einen `mqtt:`-Block ergänzen. Siehe
  [ESPHome-Doku](https://esphome.io/components/mqtt.html). Den `api:`-Block
  kannst du dann entfernen. Die Aktion zum Setzen des Zählerstands musst du
  dann z. B. über `on_message` nachbilden.

---

Fertig! Wenn etwas hakt: [Fehlersuche](fehlersuche.md). Wenn alles läuft:
Erzähl es im Issue-Tracker, damit die [Kompatibilitätsliste](../README.md#kompatibilität)
wächst.

---

<sub>🤖 Diese Seite wurde mit KI-Unterstützung erstellt. Fehler gefunden? Bitte ein Issue eröffnen. Mehr dazu im [Transparenzhinweis](../README.md#-transparenzhinweis-ki-unterstützung).</sub>
