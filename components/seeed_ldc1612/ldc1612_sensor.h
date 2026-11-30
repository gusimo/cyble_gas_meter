// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2026 Guido Simon und Mitwirkende
// ESPHome-Komponente: Gaszaehler-Impulse per induktivem Sensor (LDC1612) zaehlen.
// Teil des Projekts "gaszaehler-ldc1612" - siehe LICENSE im Repository-Root.
// Nutzt die unveraenderte Seeed_LDC1612-Bibliothek (MIT, (c) Seeed Technology),
// siehe LICENSE-Seeed_LDC1612.txt in diesem Verzeichnis.

#pragma once

#include "esphome/core/component.h"
#include "esphome/core/hal.h"          // millis(), delay()
#include "esphome/core/log.h"          // ESP_LOGx
#include "esphome/core/preferences.h"  // Zählerstand über Reboots hinweg speichern
#include "esphome/components/sensor/sensor.h"
#include "Seeed_LDC1612.h"

namespace esphome {
namespace seeed_ldc1612 {

static const char *const TAG = "ldc1612";

class LDC1612Sensor final : public Component, public sensor::Sensor {
 public:
  LDC1612Sensor() = default;

  // --- Werden aus der YAML (sensor.py) gesetzt ---
  void set_i2c_pins(int8_t sda, int8_t scl) {
    this->sda_pin_ = sda;
    this->scl_pin_ = scl;
  }
  void set_thresholds(uint32_t low, uint32_t high) {
    this->threshold_low_ = low;
    this->threshold_high_ = high;
  }
  void set_volume_per_pulse(double v) { this->volume_per_pulse_ = v; }

  // Zaehlerstand manuell setzen (z. B. per Home-Assistant-Aktion), damit der
  // Sensor den echten Stand des Zaehlwerks anzeigt.
  void set_total(double value) {
    if (value < 0) {
      ESP_LOGW(TAG, "Negativer Zaehlerstand %.3f ignoriert.", value);
      return;
    }
    this->total_gas_volume_ = value;
    this->pref_.save(&this->total_gas_volume_);
    this->publish_state(this->total_gas_volume_);
    ESP_LOGI(TAG, "Zaehlerstand manuell gesetzt: %.3f m3", this->total_gas_volume_);
  }

  // Setup läuft nach der WLAN-/Logger-Initialisierung, aber vor loop().
  float get_setup_priority() const override { return setup_priority::DATA; }

  void setup() override {
    ESP_LOGCONFIG(TAG, "Initialisiere LDC1612 (SDA=GPIO%d, SCL=GPIO%d)...", this->sda_pin_, this->scl_pin_);

    // I2C-Bus explizit mit den richtigen Pins UND moderater Taktrate starten.
    // WICHTIG: Wir rufen NICHT ldc.init() auf – das würde intern Wire.begin()
    // OHNE Pins aufrufen und kann auf neueren ESP32-Arduino-Cores den Bus auf
    // die Default-Pins umlegen -> genau der I2C-NACK beim Booten. Da wir Wire
    // hier bereits korrekt starten, ist ldc.init() überflüssig.
    Wire.begin(this->sda_pin_, this->scl_pin_);
    Wire.setClock(100000);  // 100 kHz – robust auch bei etwas längeren Leitungen.

    delay(100);  // Sensor nach dem Einschalten sicher hochfahren lassen.

    // Konfiguration mit mehreren Anläufen: Der LDC1612 quittiert nach einem
    // Kaltstart gelegentlich erst nach ein paar Versuchen. Ein einzelner
    // Fehlversuch beim Booten darf den Sensor NICHT dauerhaft deaktivieren.
    bool configured = false;
    for (int attempt = 1; attempt <= 5; attempt++) {
      if (ldc.single_channel_config(CHANNEL_0) == 0) {
        configured = true;
        ESP_LOGI(TAG, "LDC1612 konfiguriert (Versuch %d/5).", attempt);
        break;
      }
      ESP_LOGW(TAG, "LDC1612 antwortet nicht (Versuch %d/5, I2C-NACK auf 0x%02X) – neuer Versuch...",
               attempt, DEFAULT_IIC_ADDR);
      delay(100);
    }

    if (!configured) {
      ESP_LOGE(TAG, "LDC1612 nach 5 Versuchen nicht erreichbar. Verkabelung/Adresse (0x%02X) pruefen!",
               DEFAULT_IIC_ADDR);
      this->mark_failed();
      return;
    }

    // Gezählten Gesamtstand aus dem Flash wiederherstellen (überlebt Neustarts).
    // Gespeichert wird als double: ein float hat nur ~7 signifikante Stellen,
    // bei Zaehlerstaenden > 10.000 m3 wuerden sich 0,01-m3-Schritte sonst
    // sichtbar verrunden.
    this->pref_ = global_preferences->make_preference<double>(this->preference_hash_);
    double restored = 0.0;
    if (this->pref_.load(&restored)) {
      this->total_gas_volume_ = restored;
      ESP_LOGI(TAG, "Gespeicherten Zaehlerstand wiederhergestellt: %.2f m3", this->total_gas_volume_);
    } else {
      // Migration: aeltere Versionen haben den Stand als float gespeichert.
      auto legacy = global_preferences->make_preference<float>(this->legacy_preference_hash_);
      float legacy_value = 0.0f;
      if (legacy.load(&legacy_value)) {
        this->total_gas_volume_ = legacy_value;
        this->pref_.save(&this->total_gas_volume_);
        ESP_LOGI(TAG, "Zaehlerstand aus alter Version uebernommen: %.2f m3", this->total_gas_volume_);
      }
    }

    ESP_LOGI(TAG, "LDC1612 erfolgreich konfiguriert. Aktueller Stand: %.2f m3", this->total_gas_volume_);
    this->publish_state(this->total_gas_volume_);
  }

  void loop() override {
    const uint32_t now = millis();

    // Nicht in jedem loop() pollen – das entlastet den I2C-Bus. Alle 20 ms
    // reicht bei weitem, um einen Impuls (Umdrehung > 1 s) sicher zu erfassen.
    if (now - this->last_read_ms_ < 20) {
      return;
    }
    this->last_read_ms_ = now;

    uint32_t raw_val = 0;
    if (ldc.get_channel_result(CHANNEL_0, &raw_val) != 0) {
      return;
    }

    // Der Seeed-Treiber liefert gelegentlich 0, wenn kein Wert bereitsteht.
    if (raw_val == 0) {
      return;
    }

    // Rohwert regelmäßig loggen – nötig, um THRESHOLD_LOW/HIGH einzustellen.
    // Beobachte diese Werte: der höchste Wert (Messmasse direkt an der Spule)
    // und der niedrigste Wert (Messmasse weit weg) bestimmen die Schwellwerte.
    if (now - this->last_log_ms_ >= 2000) {
      this->last_log_ms_ = now;
      ESP_LOGD(TAG, "Rohwert: %u (metal_detected=%s, low=%u, high=%u)", raw_val,
               this->metal_detected_ ? "true" : "false", this->threshold_low_, this->threshold_high_);
    }

    // Zählerstand regelmäßig neu publizieren (alle 60 s), auch ohne Impuls.
    // So wird die HA-Entity nach einem Verbindungsabriss wieder "bekannt",
    // ohne auf die nächste Umdrehung warten zu müssen.
    if (now - this->last_publish_ms_ >= 60000) {
      this->last_publish_ms_ = now;
      this->publish_state(this->total_gas_volume_);
    }

    // SCHWELLENWERT-LOGIK (Hysterese): ein Impuls pro Umdrehung.
    // Metall an der Spule -> Rohwert STEIGT: Impuls beim Anstieg über threshold_high,
    // Zurücksetzen (wieder scharf) beim Abfall unter threshold_low.
    if (raw_val > this->threshold_high_ && !this->metal_detected_) {
      this->metal_detected_ = true;
      this->pulse_count_++;
      this->total_gas_volume_ += this->volume_per_pulse_;

      this->pref_.save(&this->total_gas_volume_);  // Stand persistent sichern
      this->publish_state(this->total_gas_volume_);

      ESP_LOGI(TAG, "Impuls #%u erkannt! Rohwert: %u | Gesamt: %.2f m3", this->pulse_count_, raw_val,
               this->total_gas_volume_);
    } else if (raw_val < this->threshold_low_ && this->metal_detected_) {
      this->metal_detected_ = false;
    }
  }

  void dump_config() override {
    ESP_LOGCONFIG(TAG, "Seeed LDC1612 Gaszaehler:");
    ESP_LOGCONFIG(TAG, "  SDA: GPIO%d, SCL: GPIO%d", this->sda_pin_, this->scl_pin_);
    ESP_LOGCONFIG(TAG, "  Threshold low: %u, high: %u", this->threshold_low_, this->threshold_high_);
    ESP_LOGCONFIG(TAG, "  Volumen pro Impuls: %.4f m3", this->volume_per_pulse_);
    if (this->is_failed()) {
      ESP_LOGE(TAG, "  -> Kommunikation mit LDC1612 fehlgeschlagen!");
    }
  }

 protected:
  LDC1612 ldc;

  int8_t sda_pin_{5};
  int8_t scl_pin_{6};
  uint32_t threshold_low_{10000000};
  uint32_t threshold_high_{12000000};
  double volume_per_pulse_{0.01};

  bool metal_detected_{false};
  uint32_t pulse_count_{0};
  double total_gas_volume_{0.0};

  uint32_t last_read_ms_{0};
  uint32_t last_log_ms_{0};
  uint32_t last_publish_ms_{0};

  ESPPreferenceObject pref_;
  // Feste Hash-IDs, damit der Zählerstand nach Neustart wiedergefunden wird.
  const uint32_t preference_hash_{0x1DC16121UL};         // double (aktuell)
  const uint32_t legacy_preference_hash_{0x1DC16120UL};  // float (bis v0.1)
};

}  // namespace seeed_ldc1612
}  // namespace esphome
