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
#include <espframework.hpp>
#include <keg.hpp>
#include <log.hpp>
#include <uptime.hpp>
#include <utils.hpp>
#include <web.hpp>

constexpr auto PARAM_PLATFORM = "platform";
constexpr auto PARAM_BOARD = "board";
constexpr auto PARAM_APP_VER = "app_ver";
constexpr auto PARAM_APP_BUILD = "app_build";
constexpr auto PARAM_FIRMWARE_FILE = "firmware_file";
constexpr auto PARAM_CHIP_ID = "chip_id";
constexpr auto PARAM_KEGS_MAX = "kegs_max";
constexpr auto PARAM_TOTAL_HEAP = "total_heap";
constexpr auto PARAM_FREE_HEAP = "free_heap";
constexpr auto PARAM_IP = "ip";
constexpr auto PARAM_WIFI_SETUP = "wifi_setup";
constexpr auto PARAM_KEGS = "kegs";
constexpr auto PARAM_UPTIME_SECONDS = "uptime_seconds";
constexpr auto PARAM_UPTIME_MINUTES = "uptime_minutes";
constexpr auto PARAM_UPTIME_HOURS = "uptime_hours";
constexpr auto PARAM_UPTIME_DAYS = "uptime_days";

BeerWebServer::BeerWebServer(BeerConfig *config) : BaseWebServer(config) {
  _beerConfig = config;
}

void BeerWebServer::setupWebHandlers() {
  Log.notice(F("WEB : Setting up web handlers." CR));
  BaseWebServer::setupWebHandlers();

  MDNS.addService(CFG_APPNAME, "tcp", 80);
  MDNS.addServiceTxt(CFG_APPNAME, "tcp", "ver", CFG_APPVER);
  MDNS.addServiceTxt(CFG_APPNAME, "tcp", "app", CFG_APPNAME);
  MDNS.addServiceTxt(CFG_APPNAME, "tcp", "id", _webConfig->getID());

  _server->addMiddleware([this](AsyncWebServerRequest *request, ArMiddlewareNext next) {
    if (request->url() != "/api/status") _lastActivity = millis();
    next();
  });

  _server->on("/api/feature", HTTP_GET, [this](AsyncWebServerRequest *request) { webHandleFeature(request); });
  _server->on("/api/status", HTTP_GET, [this](AsyncWebServerRequest *request) { webHandleStatus(request); });
  _server->on("/api/config", HTTP_GET, [this](AsyncWebServerRequest *request) { webHandleConfigRead(request); });
  _server->on("/api/refresh", HTTP_GET, [this](AsyncWebServerRequest *request) { webHandleRefresh(request); });
  _server->on("/api/factory", HTTP_GET, [this](AsyncWebServerRequest *request) { webHandleFactoryDefaults(request); });

  AsyncCallbackJsonWebHandler *handler = new AsyncCallbackJsonWebHandler(
      "/api/config", std::bind(&BeerWebServer::webHandleConfigWrite, this, std::placeholders::_1,
                               std::placeholders::_2));
  _server->addHandler(handler);
}

void BeerWebServer::webHandleFeature(AsyncWebServerRequest *request) {
  Log.notice(F("WEB : webServer callback for /api/feature." CR));
  AsyncJsonResponse *response = new AsyncJsonResponse(false);
  JsonObject obj = response->getRoot().as<JsonObject>();

  obj[PARAM_PLATFORM] = platform;
#if defined(BOARD)
  obj[PARAM_BOARD] = BOARD;
#else
  obj[PARAM_BOARD] = "UNDEFINED";
#endif
  obj[PARAM_APP_VER] = CFG_APPVER;
  obj[PARAM_APP_BUILD] = CFG_GITREV;
  obj[PARAM_FIRMWARE_FILE] = CFG_FILENAMEBIN;
  obj[PARAM_CHIP_ID] = String(ESP.getEfuseMac(), HEX);
  obj[PARAM_KEGS_MAX] = MAX_KEGS;

  response->setLength();
  request->send(response);
}

void BeerWebServer::webHandleStatus(AsyncWebServerRequest *request) {
  Log.notice(F("WEB : webServer callback for /api/status." CR));

  // Fallback since sometimes the loop() does not always run after firmware update
  if (_rebootTask) {
    Log.notice(F("WEB : Rebooting using fallback..." CR));
    delay(500);
    ESP.restart();
  }

  AsyncJsonResponse *response = new AsyncJsonResponse(false);
  JsonObject obj = response->getRoot().as<JsonObject>();

  obj[PARAM_ID] = _webConfig->getID();
  obj[PARAM_MDNS] = _webConfig->getMDNS();
  obj[PARAM_RSSI] = WiFi.RSSI();
  obj[PARAM_SSID] = WiFi.SSID();
  obj[PARAM_IP] = WiFi.localIP().toString();
  obj[PARAM_TOTAL_HEAP] = ESP.getHeapSize();
  obj[PARAM_FREE_HEAP] = ESP.getFreeHeap();
  obj[PARAM_WIFI_SETUP] = _wifiSetup;
  obj[PARAM_UPTIME_SECONDS] = myUptime.getSeconds();
  obj[PARAM_UPTIME_MINUTES] = myUptime.getMinutes();
  obj[PARAM_UPTIME_HOURS] = myUptime.getHours();
  obj[PARAM_UPTIME_DAYS] = myUptime.getDays();

  JsonArray kegs = obj[PARAM_KEGS].to<JsonArray>();
  for (int i = 0; i < myKegs.size(); i++) {
    const KegData &k = myKegs.get(i);
    JsonObject o = kegs.add<JsonObject>();
    o["index"] = i;
    o["name"] = k.name;
    o["style"] = k.style;
    if (!isnan(k.abv)) o["abv"] = k.abv;
    if (!isnan(k.size)) o["size"] = k.size;
    if (!isnan(k.remaining)) o["remaining"] = k.remaining;
    if (!isnan(k.temp)) o["temp"] = k.temp;
    if (k.percent() >= 0) o["percent"] = k.percent();
    o["age"] = k.updated == 0 ? -1 : static_cast<int>((millis() - k.updated) / 1000);
  }
  obj["sample"] = myKegs.isSample();

  response->setLength();
  request->send(response);
}

void BeerWebServer::webHandleConfigRead(AsyncWebServerRequest *request) {
  if (!isAuthenticated(request)) return;

  Log.notice(F("WEB : webServer callback for /api/config(read)." CR));
  AsyncJsonResponse *response = new AsyncJsonResponse(false);
  JsonObject obj = response->getRoot().as<JsonObject>();
  _webConfig->createJson(obj);
  response->setLength();
  request->send(response);
}

void BeerWebServer::webHandleConfigWrite(AsyncWebServerRequest *request, JsonVariant &json) {
  if (!isAuthenticated(request)) return;

  Log.notice(F("WEB : webServer callback for /api/config(write)." CR));
  JsonObject obj = json.as<JsonObject>();
  _webConfig->parseJson(obj);
  obj.clear();
  _webConfig->saveFile();
  _refreshTask = true;  // Show the new settings on the display

  AsyncJsonResponse *response = new AsyncJsonResponse(false);
  obj = response->getRoot().as<JsonObject>();
  obj[PARAM_SUCCESS] = true;
  obj[PARAM_MESSAGE] = "Configuration updated";
  obj[PARAM_MESSAGE_CODE] = ESPFWK_WEB_ERR("CONFIG_UPDATED");
  response->setLength();
  request->send(response);
}

void BeerWebServer::webHandleRefresh(AsyncWebServerRequest *request) {
  if (!isAuthenticated(request)) return;

  Log.notice(F("WEB : webServer callback for /api/refresh." CR));
  _refreshTask = true;

  AsyncJsonResponse *response = new AsyncJsonResponse(false);
  JsonObject obj = response->getRoot().as<JsonObject>();
  obj[PARAM_SUCCESS] = true;
  obj[PARAM_MESSAGE] = "Scheduled display update";
  response->setLength();
  request->send(response);
}

void BeerWebServer::webHandleFactoryDefaults(AsyncWebServerRequest *request) {
  if (!isAuthenticated(request)) return;

  Log.notice(F("WEB : webServer callback for /api/factory." CR));
  _beerConfig->saveFileWifiOnly();
  LittleFS.end();

  AsyncJsonResponse *response = new AsyncJsonResponse(false);
  JsonObject obj = response->getRoot().as<JsonObject>();
  obj[PARAM_SUCCESS] = true;
  obj[PARAM_MESSAGE] = "Factory reset completed, rebooting";
  response->setLength();
  request->send(response);

  Log.notice(F("WEB : Scheduling reboot." CR));
  _rebootTimer = millis();
  _rebootTask = true;
}

// EOF
