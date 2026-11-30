# Rechtliches & Sicherheit

> Kurzfassung: Das Projekt liest **von außen und berührungslos** mit, was ohnehin
> auf dem Zählwerk passiert. Es greift nicht in den Zähler ein, nutzt keine
> fremde Software oder Dokumentation und ist kein offizielles Produkt.
> Nachbau und Betrieb erfolgen auf eigene Verantwortung.
>
> *Dies ist keine Rechtsberatung. Bei konkreten Fragen wende dich an deinen
> Messstellenbetreiber oder eine Fachanwältin bzw. einen Fachanwalt.*

## 1. Keine Verbindung zu Herstellern

Dieses Projekt ist ein privates, nicht-kommerzielles Community-Projekt. Es
steht in **keiner** geschäftlichen oder sonstigen Verbindung zu
Zählerherstellern, Messstellenbetreibern, Netzbetreibern oder den Inhabern der
genannten Marken. Es wird von ihnen weder unterstützt noch geprüft oder
empfohlen.

Produkt- und Markennamen wie „Cyble“ oder „BK-G4“ werden nur **beschreibend**
genannt, damit du erkennst, ob dein Zähler passt. Alle Marken gehören ihren
jeweiligen Inhabern. Es werden keine Logos, Produktfotos, Datenblätter oder
sonstigen Materialien Dritter verwendet.

## 2. Was das Projekt tut und was nicht

**Es tut:**

- eine Spule **außen** vor das Zählwerk halten
- per Induktion erkennen, wann das Metall-Target der letzten Rolle vorbeikommt
  (ein allgemein bekannter physikalischer Effekt, wie bei jedem
  Metalldetektor)
- die Umdrehungen zählen

**Es tut nicht:**

- den Zähler öffnen, verändern, anbohren, dauerhaft bekleben oder elektrisch
  kontaktieren
- Plomben, Eichmarken oder Sicherungen berühren oder entfernen
- ein fremdes Protokoll, eine Firmware oder eine Schnittstellenspezifikation
  nachbilden oder analysieren
- Schutzmaßnahmen umgehen
- Bauteile oder Software des Herstellers verwenden oder kopieren

Der Hardware-Träger, die Firmware-Logik und die Dokumentation sind eigene
Entwicklungen. Der einzige fremde Code ist der quelloffene Seeed-Treiber für
den LDC1612 (MIT-Lizenz, unverändert, mit Lizenzhinweis, siehe
[THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md)).

## 3. Der Zähler gehört nicht dir

Der Gaszähler ist in aller Regel Eigentum deines **Messstellenbetreibers**. Er
ist geeicht und plombiert. Daraus folgt:

- **Keine Eingriffe am Zähler.** Der Träger wird nur an den vorhandenen
  Halterungen befestigt (Nase und Schraube) oder notfalls mit ablösbarem
  Klebeband. Er muss sich jederzeit **rückstandsfrei und ohne Schäden** wieder
  entfernen lassen. Kein Bohren, kein Gewindeschneiden, nichts über Plomben.
- Muss der Zähler getauscht oder geprüft werden, **nimm den Sensor vorher ab**
  oder lass ihn abnehmen.
- Im Zweifel frag deinen Messstellenbetreiber, ob er gegen einen äußerlich
  angesetzten Sensor Einwände hat. Viele Betreiber dulden optische oder
  induktive Leseköpfe, verbindlich ist aber nur seine Aussage.

## 4. Keine geeichte Messung

Die von diesem Projekt erfassten Werte sind **nicht geeicht** im Sinne des
Mess- und Eichgesetzes (MessEG). Sie dienen nur der privaten
Verbrauchsbeobachtung. **Maßgeblich für Abrechnungen ist ausschließlich das
Zählwerk des Gaszählers.** Durch Stromausfälle, Fehlkalibrierung o. ä. kann
der erfasste Wert vom Zählwerk abweichen.

## 5. Sicherheit: Gas ist kein Spielzeug

- **Riechst du Gas?** Nichts Elektrisches schalten (auch keine Stecker ziehen,
  kein Licht, kein Handy im Raum). Fenster und Türen öffnen, Haus verlassen,
  von draußen den **Entstörungsdienst deines Gasnetzbetreibers** oder **112**
  anrufen.
- Die Schaltung arbeitet mit **Schutzkleinspannung** (5 V USB, 3,3 V Logik).
  Das Netzteil sollte ein geprüftes Markennetzteil (CE) sein und möglichst
  nicht direkt am Zähler stecken.
- An **Gasleitungen, Armaturen und Verschraubungen** wird nichts befestigt,
  nichts belastet und nichts verändert.
- Kabel zugentlastet und so verlegen, dass niemand daran hängenbleibt.
- Ist dein Zählerraum besonderen Vorschriften unterworfen oder bist du
  unsicher, frag eine Fachkraft (Installateur, Netzbetreiber).

## 6. Haftung

Die Software steht unter der [GNU GPL v3 oder später](../LICENSE) und wird **„wie sie ist“**,
ohne jede Gewährleistung bereitgestellt. Das gilt auch für Doku, Schaltplan und
3D-Modelle (CC BY-SA 4.0). Nachbau, Montage und Betrieb erfolgen **auf eigenes
Risiko**. Die Autorinnen und Autoren haften nicht für Schäden am Zähler, an
Gebäuden oder Personen, für Folgekosten oder für falsche Messwerte, soweit
gesetzlich zulässig.

## 7. Zur Kritik in der README

Die kritischen Anmerkungen in der README zu proprietären Zubehörlösungen und
deren Preisen sind die **persönliche Meinung** des Autors aus Sicht eines
Heimautomatisierers. Preisangaben sind ungefähre Richtwerte von Händlern
(Stand Ende 2026) und können abweichen. Es wird keinem Unternehmen ein
rechtswidriges Verhalten unterstellt. Proprietäre Lösungen haben für viele
Anwender ihre Berechtigung. Dieses Projekt ist nur eine offene Alternative.

## 8. Datenschutz

Verbrauchsdaten können Rückschlüsse auf Anwesenheit und Gewohnheiten zulassen.
Die Daten bleiben in deinem lokalen Netz, solange du sie nicht selbst
weiterleitest. Wenn du Logs, Screenshots oder Fotos in Issues teilst, entferne
die **Zählernummer** und deine **Secrets** (WLAN, API-Schlüssel).

---

<sub>🤖 Diese Seite wurde mit KI-Unterstützung erstellt. Fehler gefunden? Bitte ein Issue eröffnen. Mehr dazu im [Transparenzhinweis](../README.md#-transparenzhinweis-ki-unterstützung).</sub>
