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
#ifndef SRC_WEB_HPP_
#define SRC_WEB_HPP_

#include <basewebserver.hpp>
#include <config.hpp>

class BeerWebServer : public BaseWebServer {
 private:
  BeerConfig *_beerConfig;
  volatile bool _refreshTask = false;
  volatile uint32_t _lastActivity = 0;  // millis() of the last request from a user

  void setupWebHandlers() override;
  void webHandleFeature(AsyncWebServerRequest *request);
  void webHandleStatus(AsyncWebServerRequest *request);
  void webHandleConfigRead(AsyncWebServerRequest *request);
  void webHandleConfigWrite(AsyncWebServerRequest *request, JsonVariant &json);
  void webHandleRefresh(AsyncWebServerRequest *request);
  void webHandleFactoryDefaults(AsyncWebServerRequest *request);

 public:
  explicit BeerWebServer(BeerConfig *config);

  // True once if the display should be updated (set by config changes and /api/refresh)
  // millis() of the last request from the ui. The status polling done by the ui does not count,
  // otherwise an open browser tab would keep the device awake.
  uint32_t getLastActivity() const { return _lastActivity; }

  bool consumeRefreshRequest() {
    const bool r = _refreshTask;
    _refreshTask = false;
    return r;
  }
};

#endif  // SRC_WEB_HPP_

// EOF
