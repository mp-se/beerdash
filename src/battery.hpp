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
#ifndef SRC_BATTERY_HPP_
#define SRC_BATTERY_HPP_

#include <Arduino.h>

// Battery is read from the AXP2101 power management chip on the I2C bus of the
// Waveshare ESP32-S3-ePaper-3.97 (SDA=41, SCL=42, address 0x34).
constexpr int BATTERY_I2C_SDA = 41;
constexpr int BATTERY_I2C_SCL = 42;
constexpr uint8_t BATTERY_PMU_ADDR = 0x34;

// Battery charge in percent, or -1 if no battery is connected or the chip does not answer.
int readBatteryPercent();

#endif  // SRC_BATTERY_HPP_

// EOF
