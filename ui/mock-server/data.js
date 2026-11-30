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
/*
 * Project specific data objects, should contain configData, statusData and featureData as minimum
 */

export var configData = {
  // Device configuration
  id: '7376ef',
  mdns: 'beerdash',
  temp_unit: 'C',
  locale: 'en',
  dark_mode: false,
  timezone: 'CET-1CEST,M3.5.0,M10.5.0/3',
  // Wifi
  wifi_scan_ap: true,
  wifi_portal_timeout: 120,
  wifi_connect_timeout: 20,
  wifi_ssid: 'network A',
  wifi_ssid2: '',
  wifi_pass: 'password',
  wifi_pass2: '',
  wifi_direct_ssid: '',
  wifi_direct_pass: '',
  // Display
  refresh_interval: 15,
  layout: 0,
  deep_sleep: true,
  brewgraph_token: '',
}

export var statusData = {
  id: '7376ef',
  rssi: -56,
  mdns: 'beerdash',
  wifi_ssid: 'wifi',
  total_heap: 300000,
  free_heap: 150000,
  ip: '192.0.0.1',
  wifi_setup: false,
  uptime_seconds: 12,
  uptime_minutes: 34,
  uptime_hours: 5,
  uptime_days: 1,
  display_updated_age: 120,
  kegs: [
    {
      index: 0,
      name: 'Pale Ale',
      style: 'American Pale Ale',
      abv: 5.4,
      size: 19,
      remaining: 14.2,
      percent: 75,
      temp: 3.8,
      age: 60
    },
    {
      index: 1,
      name: 'Stout',
      style: 'Dry Irish Stout',
      abv: 4.2,
      size: 19,
      remaining: 6.5,
      percent: 34,
      temp: 4.1,
      age: 60
    },
    {
      index: 2,
      name: 'Pilsner',
      style: 'Czech Pilsner',
      abv: 4.8,
      size: 19,
      remaining: 18.1,
      percent: 95,
      temp: 3.6,
      age: 60
    }
  ]
}

export var featureData = {
  board: 'ESP32S3_EPAPER_397',
  platform: 'esp32s3',
  app_ver: '0.1.0',
  app_build: 'gitrev',
  chip_id: '7376ef',
  firmware_file: 'firmware32s3epaper397.bin',
  kegs_max: 4
}

// EOF
