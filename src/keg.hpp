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
#ifndef SRC_KEG_HPP_
#define SRC_KEG_HPP_

#include <Arduino.h>

#include <config.hpp>

// What is shown for one keg. Built from the configuration and optionally updated from a remote
// data source.
struct KegData {
  String name;
  String style;
  float abv = NAN;
  float size = NAN;       // Liters
  float remaining = NAN;  // Liters
  float temp = NAN;       // Celsius
  uint32_t updated = 0;   // millis() when fetched from remote source, 0 = sample data

  // Fill level 0-100, or -1 if unknown
  int percent() const {
    if (isnan(size) || size <= 0 || isnan(remaining)) return -1;
    return constrain(static_cast<int>(roundf(remaining * 100.0f / size)), 0, 100);
  }
};

class KegList {
 private:
  KegData _kegs[MAX_KEGS];
  int _count = 0;
  bool _sample = false;

  bool fetchUrl(const char* url, JsonDocument& doc, int timeoutSec);
  bool fetchBrewgraph(const BeerConfig& cfg);

 public:
  int size() const { return _count; }
  bool isSample() const { return _sample; }
  const KegData& get(int idx) const { return _kegs[idx]; }

  // Fill the list with sample data, used until a BrewGraph token has been entered.
  void loadSample();

  // Update the list from the BrewGraph integration if enabled, returns true if data was fetched.
  bool fetch(const BeerConfig& cfg);
};

extern KegList myKegs;

#endif  // SRC_KEG_HPP_

// EOF
