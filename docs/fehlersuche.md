# Fehlersuche

## Der Sensor wird nicht gefunden

**Log:** `LDC1612 antwortet nicht (Versuch x/5, I2C-NACK auf 0x2B)` bzw.
`LDC1612 nach 5 Versuchen nicht erreichbar`

- **Verdrahtung prüfen.** Sind SDA und SCL vertauscht? SDA = D4/GPIO5,
  SCL = D5/GPIO6.
- **Spannung**: VCC an **3V3**, nicht an 5 V.
- **Kein `i2c:`-Block** in der YAML! Der Treiber verwaltet den Bus selbst.
  Ein zusätzlicher ESPHome-I²C-Bus auf denselben Pins stört die
  Initialisierung.
- **Adresse**: Das Grove-Modul nutzt standardmäßig **0x2B**. Zum Prüfen
  kannst du *vorübergehend* eine minimale YAML nur mit
  `i2c: { sda: GPIO5, scl: GPIO6, scan: true }` flashen. Im Log steht dann
  `Found i2c device at 0x2B`.
- Gelegentliche NACKs direkt nach einem Kaltstart sind normal. Deshalb versucht
  die Firmware es bis zu fünfmal.

## „can't detect coil Coil Inductance!!!“

Diese Meldung kommt aus dem Seeed-Treiber und bedeutet: Kein Schwingkreis
erkannt.

- Ist die Spule an **CH0** angeschlossen und richtig eingesteckt?
- Liegt die Spule direkt auf **großflächigem Metall** (Rohr, Blech)? Das
  dämpft den Schwingkreis zu stark.

## ERR_UR / ERR_OR / Watchdog-Fehler

`Under range` / `Over range` heißt: Der Rohwert liegt außerhalb des
Messbereichs. Meist ist die Spule zu nah an viel Metall oder hat einen
Wackelkontakt.

## Es werden keine Impulse gezählt

- Siehst du im Log **steigende Rohwerte**, wenn sich die Rolle dreht? Wenn
  nicht, sitzt die Spule nicht vor dem Target. Dann die Montage korrigieren.
- Steigen die Werte, aber `metal_detected` bleibt `false`? Dann liegt
  `threshold_high` zu hoch. Siehe [Kalibrierung](kalibrierung.md).
- Bleibt `metal_detected` dauerhaft `true`? Dann liegt `threshold_low` unter
  dem Ruhewert.

## Es wird doppelt gezählt

Die Hysterese ist zu schmal. Vergrößere den Abstand zwischen `threshold_low`
und `threshold_high`. Siehe [Kalibrierung](kalibrierung.md#kontrolle).

## Der Zählerstand ist nach einem Update/Neustart weg

- Der Stand wird im Flash (NVS) gespeichert und übersteht normale Neustarts
  und OTA-Updates.
- Bei einem **Flash per USB mit „Erase“** oder einem Wechsel der Partitionen
  ist er weg. Dann einfach neu setzen ([Anleitung, Schritt 8](anleitung.md#8-zählerstand-übernehmen)).
- Beim Update von einer älteren Version dieser Komponente (Stand als `float`
  gespeichert) wird der Wert beim ersten Start automatisch übernommen.

## Das Gerät startet immer wieder neu

Der Seeed-Treiber wartet beim Lesen ohne Timeout auf die I²C-Antwort. Hängt
der Bus (Wackelkontakt, Störung), greift der Watchdog und startet den ESP neu.
Das ist kein Datenverlust, aber ein klares Zeichen: **Kabel und Stecker
prüfen**, Leitungen kürzen und nicht parallel zu Netzkabeln verlegen.

## Immer noch nicht?

Eröffne ein Issue mit:

- Zählertyp (ohne Zählernummer)
- deiner YAML (**ohne Secrets!**)
- einem Log-Ausschnitt über 2–3 Umdrehungen

---

<sub>🤖 Diese Seite wurde mit KI-Unterstützung erstellt. Fehler gefunden? Bitte ein Issue eröffnen. Mehr dazu im [Transparenzhinweis](../README.md#-transparenzhinweis-ki-unterstützung).</sub>
