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
import { defineStore } from 'pinia'
import { global, saveConfigState, getConfigChanges } from '@/modules/pinia'
import { resolveMessage } from '@/modules/utils'
import { logDebug, logError, logInfo } from '@mp-se/espframework-ui-components'
import { sharedHttpClient as http } from '@mp-se/espframework-ui-components'

export const useConfigStore = defineStore('config', {
  state: () => {
    return {
      // Device
      id: '',
      mdns: '',
      temp_unit: 'C',
      locale: 'en',
      dark_mode: false,
      timezone: 'CET-1CEST,M3.5.0,M10.5.0/3',
      // Wifi
      wifi_portal_timeout: 0,
      wifi_connect_timeout: 0,
      wifi_ssid: '',
      wifi_ssid2: '',
      wifi_pass: '',
      wifi_pass2: '',
      wifi_direct_ssid: '',
      wifi_direct_pass: '',
      wifi_scan_ap: false,
      // Display
      refresh_interval: 15,
      layout: 0,
      deep_sleep: true,
      // Integrations
      brewgraph_token: ''
    }
  },
  actions: {
    toJson() {
      logInfo('configStore.toJSON()')
      const dest = {}

      for (const key in this.$state) {
        if (!key.startsWith('$')) {
          dest[key] = this[key]
        }
      }

      logInfo('configStore.toJSON()', dest)
      return JSON.stringify(dest, null, 2)
    },
    async load() {
      global.disabled = true
      logInfo('configStore.load()', 'Fetching /api/config')

      try {
        const json = await http.getJson('api/config')
        logDebug('configStore.load()', json)

        this.id = json.id
        // Device
        this.mdns = json.mdns
        this.temp_unit = json.temp_unit
        this.locale = json.locale || 'en'
        this.dark_mode = json.dark_mode
        // Wifi
        this.wifi_portal_timeout = json.wifi_portal_timeout
        this.wifi_connect_timeout = json.wifi_connect_timeout
        this.wifi_ssid = json.wifi_ssid
        this.wifi_ssid2 = json.wifi_ssid2
        this.wifi_pass = json.wifi_pass
        this.wifi_pass2 = json.wifi_pass2
        this.wifi_direct_ssid = json.wifi_direct_ssid
        this.wifi_direct_pass = json.wifi_direct_pass
        this.wifi_scan_ap = json.wifi_scan_ap
        // Display
        this.refresh_interval = json.refresh_interval
        this.layout = json.layout || 0
        this.deep_sleep = json.deep_sleep !== false
        this.timezone = json.timezone || this.timezone
        // Integrations
        this.brewgraph_token = json.brewgraph_token || ''

        return true
      } catch (err) {
        logError('configStore.load()', err)
        return false
      } finally {
        global.disabled = false
      }
    },
    async sendConfig() {
      global.disabled = true
      logInfo('configStore.sendConfig()', 'Sending /api/config')

      const data = getConfigChanges()
      logDebug('configStore.sendConfig()', data)

      if (JSON.stringify(data).length == 2) {
        logInfo('configStore.sendConfig()', 'No config data to store, skipping step')
        global.disabled = false
        return true
      }

      try {
        await http.postJson('api/config', data)
        logInfo('configStore.sendConfig()', 'Sending /api/config completed')
        return true
      } catch (err) {
        logError('configStore.sendConfig()', err)
        return false
      } finally {
        global.disabled = false
      }
    },
    async sendFilesystemRequest(data, callback) {
      global.disabled = true
      logInfo('configStore.sendFilesystemRequest()', 'Sending filesystem request', data)

      try {
        const res = await http.filesystemRequest(data)
        const success = !!res?.success
        const text = res?.text ?? ''

        if (callback) callback(success, text)
        return { success, text }
      } catch (err) {
        logError('configStore.sendFilesystemRequest()', err)
        if (callback) callback(false, '')
        return { success: false, text: '' }
      } finally {
        global.disabled = false
      }
    },
    async refreshDisplay() {
      global.clearMessages()
      global.disabled = true
      logInfo('configStore.refreshDisplay()', 'Fetching /api/refresh')

      try {
        const json = await http.getJson('api/refresh')
        if (json.success) {
          global.messageSuccess = resolveMessage(json.message_code, json.message)
          return true
        }
        global.messageError = resolveMessage(json.message_code, json.message)
        return false
      } catch (err) {
        logError('configStore.refreshDisplay()', err)
        global.messageError = 'Failed to request display refresh'
        return false
      } finally {
        global.disabled = false
      }
    },
    async restart() {
      global.clearMessages()
      global.disabled = true
      try {
        const res = await http.restart(this.mdns, { redirectDelayMs: 8000 })
        if (res.success && res.json && res.json.status === true) {
          global.messageSuccess =
            resolveMessage(res.json.message_code, res.json.message || '') +
            ' Redirecting to http://' +
            this.mdns +
            '.local in 8 seconds.'
          logInfo('configStore.restart()', 'Restart requested, redirect scheduled')
        } else if (res.success && res.json) {
          global.messageError =
            resolveMessage(res.json.message_code, res.json.message) || 'Failed to restart device'
        } else {
          global.messageError = 'Failed to request restart'
        }
      } catch (err) {
        logError('configStore.restart()', err)
        global.messageError = 'Failed to do restart'
      } finally {
        global.disabled = false
      }
    },
    async sendWifiScan() {
      global.disabled = true
      logInfo('configStore.sendWifiScan()', 'Sending /api/wifi')
      try {
        await http.request('api/wifi')
        logInfo('configStore.sendWifiScan()', 'Sending /api/wifi completed')
        return true
      } catch (err) {
        logError('configStore.sendWifiScan()', err)
        return false
      }
    },
    async getWifiScanStatus() {
      logInfo('configStore.getWifiScanStatus()', 'Fetching /api/wifi/status')
      try {
        const json = await http.getJson('api/wifi/status')
        logDebug('configStore.getWifiScanStatus()', json)
        logInfo('configStore.getWifiScanStatus()', 'Fetching /api/wifi/status completed')
        return { success: true, data: json }
      } catch (err) {
        logError('configStore.getWifiScanStatus()', err)
        return { success: false, data: null }
      }
    },
    async saveAll() {
      global.clearMessages()
      global.disabled = true

      try {
        const configSuccess = await this.sendConfig()
        if (!configSuccess) {
          global.messageError = 'Failed to store configuration to device'
          return false
        }

        global.messageSuccess = 'Configuration has been saved to device'
        saveConfigState()
        return true
      } catch (error) {
        logError('configStore.saveAll()', error)
        global.messageError = 'Failed to save configuration'
        return false
      } finally {
        global.disabled = false
      }
    },
    async runWifiScan() {
      global.disabled = true
      logInfo('configStore.runWifiScan()', 'Starting wifi scan')

      try {
        const started = await this.sendWifiScan()
        if (!started) {
          global.messageError = 'Failed to start wifi scan'
          return { success: false }
        }

        while (true) {
          const statusRes = await this.getWifiScanStatus()
          if (!statusRes.success) {
            global.messageError = 'Failed to get wifi scan status'
            return { success: false }
          }

          if (statusRes.data.status) {
            await new Promise((r) => setTimeout(r, 2000))
            continue
          }

          return { success: statusRes.data.success, data: statusRes.data }
        }
      } finally {
        global.disabled = false
      }
    }
  }
})
