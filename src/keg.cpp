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
#include <HTTPClient.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <WiFiClientSecure.h>

#include <keg.hpp>
#include <log.hpp>

namespace {
constexpr auto BREWGRAPH_TAPS_URL = "https://display.brewgraph.com/t/";

struct SampleKeg {
  const char* name;
  const char* style;
  float abv, size, remaining, temp;
};

const SampleKeg SAMPLE_KEGS[MAX_KEGS] = {
    {"Hazy IPA", "New England IPA", 6.5f, 19.0f, 13.7f, 3.8f},
    {"Pilsner", "Czech Pilsner", 4.8f, 19.0f, 17.1f, 3.5f},
    {"Oatmeal Stout", "Stout", 5.5f, 19.0f, 7.2f, 4.0f},
    {"Saison", "Farmhouse Ale", 6.2f, 19.0f, 1.9f, 4.4f},
};
}  // namespace

KegList myKegs;

void KegList::loadSample() {
  _sample = true;
  for (_count = 0; _count < MAX_KEGS; _count++) {
    const SampleKeg& s = SAMPLE_KEGS[_count];
    KegData& k = _kegs[_count];
    k = KegData();
    k.name = s.name;
    k.style = s.style;
    k.abv = s.abv;
    k.size = s.size;
    k.remaining = s.remaining;
    k.temp = s.temp;
  }
}

bool KegList::fetchUrl(const char* url, JsonDocument& doc, int timeoutSec) {
  HTTPClient http;
  WiFiClientSecure secure;
  WiFiClient plain;

  if (String(url).startsWith("https://")) {
    secure.setInsecure();  // Data is not sensitive, avoids handling certificates
    http.begin(secure, url);
  } else {
    http.begin(plain, url);
  }
  http.setTimeout(timeoutSec * 1000);
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);

  const int code = http.GET();
  if (code != 200) {
    Log.error(F("KEG : Fetching %s failed, code=%d." CR), url, code);
    http.end();
    return false;
  }

  const String body = http.getString();
  http.end();

  const DeserializationError err = deserializeJson(doc, body);
  if (err) {
    Log.error(F("KEG : Parsing response from %s failed: %s." CR), url, err.c_str());
    return false;
  }
  return true;
}

// BrewGraph public tap list (https://display.brewgraph.com/t/<token>): [{"tapName","beerName","style","abv","serving":{"totalVolume",
// "volumeRemaining","temperature"}}, ...].
bool KegList::fetchBrewgraph(const BeerConfig& cfg) {
  JsonDocument doc;
  const String url = String(BREWGRAPH_TAPS_URL) + cfg.getBrewgraphToken();
  if (!fetchUrl(url.c_str(), doc, cfg.getPushTimeout())) return false;
  if (!doc.is<JsonArray>()) {
    Log.error(F("KEG : BrewGraph response is not a list of taps." CR));
    return false;
  }

  int count = 0;
  for (JsonObjectConst tap : doc.as<JsonArrayConst>()) {
    if (count >= MAX_KEGS) break;
    KegData& k = _kegs[count++];
    k = KegData();

    // A tap without a beer is shown with the tap name and no data
    k.name = tap["beerName"].is<const char*>() ? tap["beerName"].as<String>()
                                               : tap["tapName"].as<String>();
    if (tap["style"].is<const char*>()) k.style = tap["style"].as<String>();
    if (tap["abv"].is<float>()) k.abv = tap["abv"].as<float>();

    JsonObjectConst serving = tap["serving"];
    if (serving["totalVolume"].is<float>()) k.size = serving["totalVolume"].as<float>();
    if (serving["volumeRemaining"].is<float>()) k.remaining = serving["volumeRemaining"].as<float>();
    if (serving["temperature"].is<float>()) k.temp = serving["temperature"].as<float>();
    k.updated = millis();
  }

  if (count == 0) return false;  // Keep what we have
  _count = count;
  _sample = false;
  return true;
}

bool KegList::fetch(const BeerConfig& cfg) {
  if (strlen(cfg.getBrewgraphToken()) == 0) return false;
  return fetchBrewgraph(cfg);
}

// EOF
