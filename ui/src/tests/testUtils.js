import { createPinia, setActivePinia } from 'pinia'
import { vi } from 'vitest'

export function createTestingPinia() {
  const pinia = createPinia()
  setActivePinia(pinia)
  return pinia
}

export function resetAllMocks() {
  vi.clearAllMocks()
}

export const mockConfigState = {
  id: 'test-id',
  mdns: 'beerdash-test',
  temp_unit: 'C',
  dark_mode: false,
  wifi_portal_timeout: 0,
  wifi_connect_timeout: 0,
  wifi_ssid: 'test-ssid',
  wifi_ssid2: '',
  wifi_pass: 'test-pass',
  wifi_pass2: '',
  wifi_direct_ssid: '',
  wifi_direct_pass: '',
  wifi_scan_ap: false,
  refresh_interval: 15,
}

export const mockStatusState = {
  id: 'test-id',
  rssi: -50,
  mdns: 'beerdash-test',
  wifi_ssid: 'test-ssid',
  ip: '192.168.1.100',
  total_heap: 64,
  free_heap: 32,
  wifi_setup: true,
  connected: true,
  display_updated_age: 120,
  kegs: [
    {
      index: 0,
      name: 'Test',
      style: 'IPA',
      abv: 5,
      size: 19,
      remaining: 10,
      percent: 53,
      temp: 4,
      age: 30
    }
  ]
}

export const mockGlobalState = {
  id: 'test-id',
  platform: 'ESP32',
  board: 'ESP32S3_EPAPER_397',
  app_ver: '0.1.0',
  app_build: '42',
  firmware_file: 'beerdash.bin',
  ui: {
    enableManualWifiEntry: false,
    enableScanForStrongestAp: true
  },
  feature: {
    kegs_max: 4
  },
  initialized: true,
  disabled: false,
  configChanged: false,
  messageError: '',
  messageWarning: '',
  messageSuccess: '',
  messageInfo: ''
}
