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
#include <WiFi.h>
#include <driver/rtc_io.h>
#include <esp_sleep.h>

#include <battery.hpp>
#include <config.hpp>
#include <dashboard.hpp>
#include <epd_display.hpp>
#include <keg.hpp>
#include <log.hpp>
#include <looptimer.hpp>
#include <ota_guard.hpp>
#include <serialws.hpp>
#include <uptime.hpp>
#include <web.hpp>
#include <wificonnection.hpp>

constexpr auto CFG_FILENAME = "/beerdash.json";
constexpr auto CFG_AP_SSID = "beerdash";
constexpr auto CFG_AP_PASS = "password";

// In config mode (web ui available) the device goes back to sleep after this long without use
constexpr uint32_t CONFIG_MODE_IDLE_MS = 5 * 60 * 1000;
constexpr uint32_t MIN_SLEEP_MS = 60 * 1000;

#if !defined(USER_SSID)
#define USER_SSID ""
#define USER_PASS ""
#endif

SerialDebug mySerial;
OtaGuard myOtaGuard;
BeerConfig myConfig(CFG_APPNAME, CFG_FILENAME);
WifiConnection myWifi(&myConfig, CFG_AP_SSID, CFG_AP_PASS, CFG_APPNAME, USER_SSID, USER_PASS);
BeerWebServer myWebServer(&myConfig);
SerialWebSocket mySerialWebSocket;
EpdDisplay myDisplay;

LoopTimer wifiRetryTimer(30 * 1000);  // Reconnect attempts when wifi is lost

bool wifiSetupMode = false;  // No wifi configured, stays awake until wifi has been set up
bool configMode = false;     // Deep sleep is used and the web ui is up until it has been idle for a while
uint32_t lastRefresh = 0;    // millis() of last display update
uint32_t configModeStart = 0;

RTC_DATA_ATTR bool displayHasData = false;  // Kept in deep sleep, the panel is showing beers already

// Update the kegs from BrewGraph (sample data without a token). Returns false if there is nothing
// to show, a failed fetch keeps what was fetched before.
bool updateKegs() {
  if (strlen(myConfig.getBrewgraphToken()) == 0) {
    myKegs.loadSample();
    return true;
  }
  return (myWifi.isConnected() && myKegs.fetch(myConfig)) || myKegs.size() > 0;
}

// Update the data and redraw the display. Takes a few seconds since e-paper is slow.
void refreshDisplay() {
  Log.notice(F("Main: Refreshing display, free heap=%d." CR), ESP.getFreeHeap());
  lastRefresh = millis();

  if (!updateKegs()) {
    if (displayHasData) {
      Log.warning(F("Main: Could not fetch the tap list, keeping what is on the display." CR));
      return;  // The panel keeps its image without power
    }
    // Nothing to show yet, tell the user instead of showing sample data
    drawMessage(myDisplay, "No data from BrewGraph", "Could not fetch the tap list",
                "Check the token and the wifi", "Next attempt in a while");
    myDisplay.refresh();
    return;
  }

  // While the web ui is up (config mode) the screen says so and where to find it
  const String address = WiFi.isConnected() ? WiFi.localIP().toString() : String("no wifi");
  drawDashboard(myDisplay, myKegs, myConfig.getLayout(), readBatteryPercent(),
                configMode ? address.c_str() : nullptr);
  myDisplay.refresh();
  displayHasData = true;
}

// Show how to reach the web ui, the screen is updated with the beers again when going back to sleep
void drawConfigMode() {
  char line1[64], line2[64];
  snprintf(line1, sizeof(line1), "Open http://%s", WiFi.isConnected() ? WiFi.localIP().toString().c_str()
                                                                         : "(no wifi)");
  snprintf(line2, sizeof(line2), "or http://%s.local", myConfig.getMDNS());
  drawMessage(myDisplay, "Config mode", line1, line2, "Goes to sleep after 5 minutes without use");
  myDisplay.refresh();
}

// Deep sleep until the next update, or until the BOOT button is pressed (config mode).
void sleepNow() {
  const uint32_t interval = static_cast<uint32_t>(myConfig.getRefreshInterval()) * 60 * 1000;
  const uint32_t awake = millis();
  const uint32_t sleepMs = interval > awake + MIN_SLEEP_MS ? interval - awake : MIN_SLEEP_MS;

  Log.notice(F("Main: Device was awake for %d.%03d s, going to deep sleep for %d s." CR),
             awake / 1000, awake % 1000, sleepMs / 1000);

  myWifi.stopDoubleReset();  // Sleeping is not a reset, do not leave a pending reset count
  myOtaGuard.markValid();    // The firmware has completed a full cycle
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);

  const gpio_num_t wakePin = static_cast<gpio_num_t>(WAKE_BUTTON_PIN);
  rtc_gpio_pullup_en(wakePin);  // Button is active low
  rtc_gpio_pulldown_dis(wakePin);
  esp_sleep_enable_ext0_wakeup(wakePin, 0);
  esp_sleep_enable_timer_wakeup(static_cast<uint64_t>(sleepMs) * 1000);
  Serial.flush();
  esp_deep_sleep_start();
}

// Start the access point and show how to reach it. Stays awake until wifi has been set up.
void startWifiSetup() {
  Log.notice(F("Main: Entering WIFI Setup." CR));
  myWebServer.setWifiSetup(true);
  myWifi.enableImprov(true);
  myWifi.startAP();

  char ssid[40], pass[40];
  snprintf(ssid, sizeof(ssid), "Connect to wifi: %s", CFG_AP_SSID);
  snprintf(pass, sizeof(pass), "Password: %s", CFG_AP_PASS);
  drawMessage(myDisplay, "Wifi setup", ssid, pass, "Open http://192.168.4.1 and select wifi");
  myDisplay.refresh();
}

void setup() {
  // Must be first, a hang or crash before this point cannot be rolled back
  myOtaGuard.checkBootloader();
  myOtaGuard.begin();  // May roll back to previous firmware, see ota_guard.hpp

  Log.notice(F("Main: Started setup for %s, version %s (%s)." CR), myConfig.getID(), CFG_APPVER,
             CFG_GITREV);

  if (!myDisplay.begin()) Log.error(F("Main: Failed to initialize display." CR));

  // Timer and button wake ups are not resets, so they must not count for the double reset check.
  const esp_sleep_wakeup_cause_t wakeCause = esp_sleep_get_wakeup_cause();
  const bool fromSleep =
      wakeCause == ESP_SLEEP_WAKEUP_TIMER || wakeCause == ESP_SLEEP_WAKEUP_EXT0;

  myConfig.checkFileSystem();
  if (!fromSleep) myWifi.init();  // double reset check
  myConfig.loadFile();
  myConfig.setWifiScanAP(true);

  if (!myWifi.hasConfig()) {
    Log.notice(F("Main: No wifi configuration detected, entering wifi setup." CR));
    wifiSetupMode = true;
  }

  if (!fromSleep && myWifi.isDoubleResetDetected()) {
    Log.notice(F("Main: Double reset detected, entering wifi setup." CR));
    wifiSetupMode = true;
  }

  // Deep sleep: power on and timer wake ups only update the display and sleep again. Config mode
  // (web ui up until it has been unused for a while) is started by the BOOT button while asleep,
  // or by wifi setup mode when there is no wifi configuration.
  const bool deepSleep = myConfig.isDeepSleep() && !wifiSetupMode;
  const bool cycleOnly = deepSleep && wakeCause != ESP_SLEEP_WAKEUP_EXT0;
  configMode = deepSleep && !cycleOnly;

  if (wifiSetupMode) {
    startWifiSetup();
  } else {
    Log.notice(F("Main: Connecting to WIFI." CR));
    if (strlen(myConfig.getWifiDirectSSID()) && !cycleOnly) {
      myWifi.connect(false, WIFI_AP_STA);
      myWifi.setAP(myConfig.getWifiDirectSSID(), myConfig.getWifiDirectPass());
      myWifi.startAP(WIFI_AP_STA);
    } else {
      myWifi.connect();
    }

    if (myWifi.isConnected()) {
      Log.notice(F("Main: Synchronizing time." CR));
      myWifi.timeSync(myConfig.getTimezone());
    } else {
      Log.error(F("Main: Failed to connect with WIFI." CR));
      if (!cycleOnly) {
        // Someone is waiting for the web ui (button wake or deep sleep off), offer the access point
        Log.notice(F("Main: Wifi connection failed, entering wifi setup." CR));
        wifiSetupMode = true;
        configMode = false;
        startWifiSetup();
      }
    }
  }

  if (cycleOnly) {
    refreshDisplay();
    sleepNow();
    return;
  }

  Log.notice(F("Main: Initializing the web server." CR));
  myWebServer.setupWebServer();
  mySerialWebSocket.begin(myWebServer.getWebServer(), &Serial);
  mySerial.begin(&mySerialWebSocket);

  if (configMode) {
    configModeStart = millis();
    updateKegs();  // The web ui shows the kegs, the display shows how to reach the ui
    drawConfigMode();
  } else if (!wifiSetupMode) {
    refreshDisplay();  // Show sample data until a token has been entered
  }

  Log.notice(F("Main: Startup completed." CR));
}

void loop() {
  myUptime.calculate();
  myWebServer.loop();
  mySerialWebSocket.loop();
  myWifi.loop();
  myOtaGuard.loop();  // Marks the firmware valid after it has run for a while

  if (wifiSetupMode) return;

  if (!myWifi.isConnected() && wifiRetryTimer.hasExpired()) {
    wifiRetryTimer.reset();
    Log.warning(F("Loop: Wifi was disconnected, trying to reconnect." CR));
    myWifi.connect();
  }

  if (myWebServer.consumeRefreshRequest()) refreshDisplay();

  if (configMode) {
    // Back to sleep when the ui has not been used for a while, show the beers before sleeping
    const uint32_t lastUse = max(configModeStart, myWebServer.getLastActivity());
    if (millis() - lastUse >= CONFIG_MODE_IDLE_MS) {
      Log.notice(F("Loop: Config mode idle, going to sleep." CR));
      configMode = false;  // The final picture must not say that config mode is active
      refreshDisplay();
      sleepNow();
    }
    return;
  }

  // Deep sleep is off, stay awake and update on the interval
  const uint32_t interval = static_cast<uint32_t>(myConfig.getRefreshInterval()) * 60 * 1000;
  if (millis() - lastRefresh >= interval) refreshDisplay();
}

// EOF
