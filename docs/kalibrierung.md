# Kalibrierung der Schwellwerte

Der LDC1612 liefert einen **Rohwert**, eine Zahl im zweistelligen
Millionenbereich, die von der Resonanzfrequenz des Schwingkreises abhängt. Kommt
das Metall-Target der Zählwerksrolle vor die Spule, **steigt** der Rohwert.

Die Firmware zählt einen Impuls, wenn der Rohwert über `threshold_high` steigt.
Den nächsten Impuls zählt sie erst, wenn er vorher wieder unter `threshold_low`
gefallen ist. Diese **Hysterese** verhindert Mehrfachzählungen durch Rauschen,
wenn das Target langsam an der Spule vorbeiläuft.

```
Rohwert
  ▲          ┌──┐               ┌──┐
  │  Spitze ─┤  │               │  │
  │ high ----│--│---------------│--│---- Impuls wird gezählt ↑
  │          │  │               │  │
  │ low  ----│--│---------------│--│---- wieder "scharf" ↓
  │  Ruhe ───┘  └───────────────┘  └───
  └────────────────────────────────────► Zeit
             1 Umdrehung = 0,01 m³
```

## Schritt für Schritt

1. Logger auf `DEBUG` lassen (Standard in `gaszaehler.yaml`).
2. Im ESPHome-Dashboard die **Logs** öffnen. Alle 2 Sekunden erscheint eine Zeile:
   ```
   [D][ldc1612]: Rohwert: 43353120 (metal_detected=false, low=..., high=...)
   ```
3. **Gas verbrauchen**: Warmwasser voll aufdrehen oder die Heizung hochdrehen.
   Die letzte Rolle dreht sich dann je nach Verbrauch etwa alle 10–60 Sekunden einmal.
4. Mindestens **2–3 volle Umdrehungen** beobachten und notieren:
   - **Ruhewert R**: der niedrigste, stabile Wert (Target weg von der Spule)
   - **Spitzenwert S**: der höchste Wert (Target direkt vor der Spule)
5. Schwellen berechnen, mit der Differenz **Δ = S − R**:
   - `threshold_high = R + 0,7 × Δ`
   - `threshold_low  = R + 0,3 × Δ`
6. Werte in die YAML eintragen, per WLAN neu flashen und prüfen: Jede Umdrehung
   erzeugt **genau eine** Zeile `Impuls #… erkannt!`.

## Rechenbeispiel (Prototyp)

| | Wert |
|---|---|
| Ruhe R | 43 353 000 |
| Spitze S | 43 474 000 |
| Δ | 121 000 |
| `threshold_high` = R + 0,7·Δ | ≈ 43 438 000 |
| `threshold_low` = R + 0,3·Δ | ≈ 43 389 000 |

Im Prototyp laufen `43450000` / `43400000`, also leicht konservativer. Das
funktioniert auch.

## Tipps für ein gutes Signal

- **Δ sollte möglichst groß sein.** Ein Δ von ~120 000 funktioniert, mehr ist
  besser. Je näher und mittiger die Spule vor dem Target sitzt, desto größer
  wird Δ.
- **Abstand konstant halten.** Wackelt der Träger, wandert der Ruhewert. Dann
  lieber die Befestigung verbessern, als die Schwellen „aufzuweiten“.
- **Temperatur.** Der Ruhewert driftet mit der Temperatur leicht. Liegt
  `threshold_low` zu nah am Ruhewert, kann das im Winter/Sommer Probleme machen.
  Bei Bedarf nach ein paar Wochen nachjustieren.
- **Nach dem Kalibrieren** den Logger auf `INFO` stellen. Dann ist das Log
  übersichtlicher und der ESP hat weniger zu tun.

## Kontrolle

Notiere morgens und abends den Stand am Zählwerk und vergleiche ihn mit Home
Assistant. Weicht die *Differenz* ab, stimmt etwas mit den Schwellen oder
`volume_per_pulse` nicht:

| Symptom | Ursache | Lösung |
|---|---|---|
| HA zählt **zu viel** (z. B. doppelt) | Hysterese zu schmal, Signal rauscht über `threshold_high` | Abstand `high`–`low` vergrößern |
| HA zählt **zu wenig** | Spitze erreicht `threshold_high` nicht immer | `threshold_high` senken, Spule näher ans Target |
| HA zählt **gar nicht** | Rohwert fällt nie unter `threshold_low` | `threshold_low` erhöhen (muss über dem Ruhewert liegen) |
| Faktor 10 daneben | falscher Impulswert | `volume_per_pulse` mit Typenschild abgleichen |

---

<sub>🤖 Diese Seite wurde mit KI-Unterstützung erstellt. Fehler gefunden? Bitte ein Issue eröffnen. Mehr dazu im [Transparenzhinweis](../README.md#-transparenzhinweis-ki-unterstützung).</sub>
