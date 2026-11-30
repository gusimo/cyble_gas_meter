# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (c) 2026 Guido Simon und Mitwirkende
# Teil des Projekts "gaszaehler-ldc1612" - siehe LICENSE im Repository-Root.
import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import sensor

CONF_SDA = "sda"
CONF_SCL = "scl"
CONF_THRESHOLD_LOW = "threshold_low"
CONF_THRESHOLD_HIGH = "threshold_high"
CONF_VOLUME_PER_PULSE = "volume_per_pulse"

seeed_ldc1612_ns = cg.esphome_ns.namespace("seeed_ldc1612")
LDC1612Sensor = seeed_ldc1612_ns.class_(
    "LDC1612Sensor", cg.Component, sensor.Sensor
)



def _validate_thresholds(config):
    if config[CONF_THRESHOLD_LOW] >= config[CONF_THRESHOLD_HIGH]:
        raise cv.Invalid(
            "threshold_low muss kleiner als threshold_high sein (Hysterese)."
        )
    return config


CONFIG_SCHEMA = cv.All(sensor.sensor_schema(LDC1612Sensor).extend(
    {
        # GPIO-Nummern der I2C-Pins (XIAO ESP32S3: D4=GPIO5 / D5=GPIO6).
        cv.Optional(CONF_SDA, default=5): cv.int_range(min=0, max=48),
        cv.Optional(CONF_SCL, default=6): cv.int_range(min=0, max=48),
        # Hysterese-Schwellen für den Rohwert. Im Log ablesen und anpassen!
        cv.Optional(CONF_THRESHOLD_LOW, default=10000000): cv.uint32_t,
        cv.Optional(CONF_THRESHOLD_HIGH, default=12000000): cv.uint32_t,
        # Gasvolumen pro Umdrehung/Impuls.
        cv.Optional(CONF_VOLUME_PER_PULSE, default=0.01): cv.positive_float,
    }
).extend(cv.COMPONENT_SCHEMA), _validate_thresholds)


async def to_code(config):
    var = await sensor.new_sensor(config)
    await cg.register_component(var, config)

    cg.add(var.set_i2c_pins(config[CONF_SDA], config[CONF_SCL]))
    cg.add(var.set_thresholds(config[CONF_THRESHOLD_LOW], config[CONF_THRESHOLD_HIGH]))
    cg.add(var.set_volume_per_pulse(config[CONF_VOLUME_PER_PULSE]))
