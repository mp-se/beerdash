/*
 * BeerDash
 * Copyright (c) 2026 Magnus
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 */
#include <Wire.h>

#include <battery.hpp>
#include <log.hpp>

namespace {
// AXP2101 registers
constexpr uint8_t REG_STATUS1 = 0x00;      // bit 3: battery present
constexpr uint8_t REG_GAUGE_CTRL = 0x18;   // bit 3: battery gauge enable
constexpr uint8_t REG_ADC_CTRL = 0x30;     // bit 0: battery voltage ADC enable
constexpr uint8_t REG_VBAT_H = 0x34;       // 6 bits
constexpr uint8_t REG_VBAT_L = 0x35;       // 8 bits, millivolt
constexpr uint8_t REG_BAT_PERCENT = 0xA4;  // 0-100

bool readReg(uint8_t reg, uint8_t& value) {
  Wire.beginTransmission(BATTERY_PMU_ADDR);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(BATTERY_PMU_ADDR, static_cast<uint8_t>(1)) != 1) return false;
  value = Wire.read();
  return true;
}

bool setBits(uint8_t reg, uint8_t mask) {
  uint8_t v;
  if (!readReg(reg, v)) return false;
  if ((v & mask) == mask) return true;
  Wire.beginTransmission(BATTERY_PMU_ADDR);
  Wire.write(reg);
  Wire.write(v | mask);
  return Wire.endTransmission() == 0;
}
}  // namespace

int readBatteryPercent() {
  Wire.begin(BATTERY_I2C_SDA, BATTERY_I2C_SCL, 100000);
  Wire.setTimeOut(50);

  int percent = -1;
  uint8_t status = 0;
  if (!readReg(REG_STATUS1, status)) {
    Log.warning(F("BAT : Power chip does not answer, no battery indicator." CR));
  } else if ((status & 0x08) == 0) {
    Log.notice(F("BAT : No battery connected." CR));
  } else {
    setBits(REG_ADC_CTRL, 0x01);
    setBits(REG_GAUGE_CTRL, 0x08);

    uint8_t pct = 0, vh = 0, vl = 0;
    const bool havePct = readReg(REG_BAT_PERCENT, pct);
    const bool haveV = readReg(REG_VBAT_H, vh) && readReg(REG_VBAT_L, vl);
    const int mv = haveV ? ((vh & 0x3F) << 8) | vl : 0;

    if (havePct && (pct & 0x7F) > 0 && (pct & 0x7F) <= 100) {
      percent = pct & 0x7F;
    } else if (mv > 2500) {
      percent = constrain((mv - 3300) * 100 / (4200 - 3300), 0, 100);  // Gauge not ready, estimate
    }
    Log.notice(F("BAT : Battery %d %% (gauge=%d, %d mV)." CR), percent, havePct ? (pct & 0x7F) : -1,
               mv);
  }

  Wire.end();
  return percent;
}

// EOF
