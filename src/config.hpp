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
#ifndef SRC_CONFIG_HPP_
#define SRC_CONFIG_HPP_

#include <baseconfig.hpp>

constexpr int MAX_KEGS = 4;

constexpr auto CONFIG_REFRESH_INTERVAL = "refresh_interval";
constexpr auto CONFIG_LAYOUT = "layout";
constexpr auto CONFIG_DEEP_SLEEP = "deep_sleep";
constexpr auto CONFIG_TIMEZONE = "timezone";
constexpr auto CONFIG_BREWGRAPH_TOKEN = "brewgraph_token";

class BeerConfig : public BaseConfig {
 private:
  int _refreshInterval = 15;  // Minutes between display updates
  bool _deepSleep = true;  // Sleep between updates, the web ui is only available after a wake up
  int _layout = 0;  // Display layout, see dashboard.hpp
  String _timezone = "CET-1CEST,M3.5.0,M10.5.0/3";
  String _brewgraphToken;  // Public token for the BrewGraph tap list

 public:
  BeerConfig(String baseMDNS, String fileName);

  int getRefreshInterval() const { return _refreshInterval; }
  void setRefreshInterval(int i) {
    _refreshInterval = constrain(i, 1, 1440);
    _saveNeeded = true;
  }

  const char* getBrewgraphToken() const { return _brewgraphToken.c_str(); }
  void setBrewgraphToken(String s) {
    s.trim();
    // A pasted public tap list link is accepted, the token is the last part of it
    const int slash = s.lastIndexOf('/');
    if (slash >= 0) s = s.substring(slash + 1);
    _brewgraphToken = s;
    _saveNeeded = true;
  }

  bool isDeepSleep() const { return _deepSleep; }
  void setDeepSleep(bool b) {
    _deepSleep = b;
    _saveNeeded = true;
  }

  int getLayout() const { return _layout; }
  void setLayout(int i) {
    _layout = max(0, i);
    _saveNeeded = true;
  }

  const char* getTimezone() const { return _timezone.c_str(); }
  void setTimezone(String s) {
    _timezone = s;
    _saveNeeded = true;
  }


  void createJson(JsonObject& doc) const override;
  void parseJson(JsonObject& doc) override;
};

extern BeerConfig myConfig;

#endif  // SRC_CONFIG_HPP_

// EOF
