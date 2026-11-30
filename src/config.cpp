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
#include <config.hpp>

BeerConfig::BeerConfig(String baseMDNS, String fileName) : BaseConfig(baseMDNS, fileName) {}

void BeerConfig::createJson(JsonObject& doc) const {
  createJsonBase(doc);
  createJsonWifi(doc);

  doc[CONFIG_REFRESH_INTERVAL] = getRefreshInterval();
  doc[CONFIG_LAYOUT] = getLayout();
  doc[CONFIG_DEEP_SLEEP] = isDeepSleep();
  doc[CONFIG_TIMEZONE] = getTimezone();
  doc[CONFIG_BREWGRAPH_TOKEN] = getBrewgraphToken();

}

void BeerConfig::parseJson(JsonObject& doc) {
  parseJsonBase(doc);
  parseJsonWifi(doc);

  if (!doc[CONFIG_REFRESH_INTERVAL].isNull()) setRefreshInterval(doc[CONFIG_REFRESH_INTERVAL].as<int>());
  if (!doc[CONFIG_DEEP_SLEEP].isNull()) setDeepSleep(doc[CONFIG_DEEP_SLEEP].as<bool>());
  if (!doc[CONFIG_LAYOUT].isNull()) setLayout(doc[CONFIG_LAYOUT].as<int>());
  if (!doc[CONFIG_TIMEZONE].isNull()) setTimezone(doc[CONFIG_TIMEZONE].as<String>());
  if (!doc[CONFIG_BREWGRAPH_TOKEN].isNull())
    setBrewgraphToken(doc[CONFIG_BREWGRAPH_TOKEN].as<String>());

}

// EOF
