# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (c) 2026 Guido Simon und Mitwirkende
# Teil des Projekts "gaszaehler-ldc1612" - siehe LICENSE im Repository-Root.
import esphome.codegen as cg

# Das zwingt ESPHome, das Arduino Wire-Framework für diese Komponente bereitzustellen
cg.add_library("Wire", "")
