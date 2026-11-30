<!--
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
 -->
<template>
  <div class="container">
    <p></p>
    <p class="h2">{{ t('device_settings.title') }}</p>
    <hr />

    <BsMessage v-if="config.mdns === ''" dismissable="true" message="" alert="warning">
      {{ t('device_settings.mdns_warning') }}
    </BsMessage>

    <form @submit.prevent="saveSettings" class="needs-validation" novalidate>
      <div class="row">
        <div class="col-md-12">
          <BsInputText
            v-model="config.mdns"
            maxlength="63"
            minlength="1"
            :label="t('device_settings.mdns_label')"
            :help="t('device_settings.mdns_help')"
            :badge="badge.deviceMdnsBadge()"
            :disabled="global.disabled"
          >
          </BsInputText>
        </div>

        <div class="col-md-12">
          <hr />
        </div>

        <div class="col-md-4">
          <BsInputRadio
            v-model="config.temp_unit"
            :options="tempOptions"
            :label="t('device_settings.temp_format_label')"
            width=""
            :disabled="global.disabled"
          ></BsInputRadio>
        </div>

        <div class="col-md-4">
          <BsInputRadio
            v-model="config.dark_mode"
            :options="uiOptions"
            :label="t('device_settings.ui_label')"
            width=""
            :disabled="global.disabled"
          ></BsInputRadio>
        </div>

        <div class="col-md-4">
          <BsSelect
            v-model="config.timezone"
            :options="timezoneOptions"
            :label="t('device_settings.timezone_label')"
            :help="t('device_settings.timezone_help')"
            width=""
            :disabled="global.disabled"
          ></BsSelect>
        </div>
      </div>

      <div class="row gy-2">
        <div class="col-md-12">
          <hr />
        </div>
        <div class="col-md-12">
          <button
            type="submit"
            class="btn btn-primary w-2"
            :disabled="global.disabled || !global.configChanged"
          >
            <span
              class="spinner-border spinner-border-sm"
              role="status"
              aria-hidden="true"
              v-show="global.disabled"
            ></span>
            &nbsp;{{ t('device_settings.save') }}</button
          >&nbsp;

          <button
            @click="config.restart()"
            type="button"
            class="btn btn-secondary"
            :disabled="global.disabled"
          >
            <span
              class="spinner-border spinner-border-sm"
              role="status"
              aria-hidden="true"
              v-show="global.disabled"
            ></span>
            &nbsp;{{ t('device_settings.restart') }}</button
          >&nbsp;

          <button
            @click="factory"
            type="button"
            class="btn btn-secondary"
            :disabled="global.disabled"
          >
            <span
              class="spinner-border spinner-border-sm"
              role="status"
              aria-hidden="true"
              v-show="global.disabled"
            ></span>
            &nbsp;{{ t('device_settings.factory_defaults') }}
          </button>
        </div>
      </div>
    </form>
  </div>
</template>

<script setup>
import { ref } from 'vue'
import { useI18n } from 'vue-i18n'
import { validateCurrentForm } from '@mp-se/espframework-ui-components'
import { global, config } from '@/modules/pinia'
import * as badge from '@/modules/badge'
import { resolveMessage } from '@/modules/utils'
import { logError, logInfo } from '@mp-se/espframework-ui-components'
import { sharedHttpClient as http, useTimers } from '@mp-se/espframework-ui-components'

const { t } = useI18n()
const { createTimeout } = useTimers()

const tempOptions = ref([
  { label: t('device_settings.temp_celsius'), value: 'C' },
  { label: t('device_settings.temp_fahrenheit'), value: 'F' }
])

const uiOptions = ref([
  { label: t('device_settings.ui_day_mode'), value: false },
  { label: t('device_settings.ui_dark_mode'), value: true }
])

// List of timezones, https://github.com/nayarsystems/posix_tz_db/blob/master/zones.csv
const timezoneOptions = ref([
  { label: 'America/Los Angeles', value: 'PST8PDT,M3.2.0,M11.1.0' },
  { label: 'America/Phoenix', value: 'MST7' },
  { label: 'America/Denver', value: 'MST7MDT,M3.2.0,M11.1.0' },
  { label: 'America/Chicago', value: 'CST6CDT,M3.2.0,M11.1.0' },
  { label: 'America/New York', value: 'EST5EDT,M3.2.0,M11.1.0' },
  { label: 'Europe/London', value: 'GMT0BST,M3.5.0/1,M10.5.0' },
  { label: 'Europe/Stockholm', value: 'CET-1CEST,M3.5.0,M10.5.0/3' },
  { label: 'Europe/Helsinki', value: 'EET-2EEST,M3.5.0/3,M10.5.0/4' },
  { label: 'Africa/Johannesburg', value: 'SAST-2' },
  { label: 'Asia/Singapore', value: '<+08>-8' },
  { label: 'Asia/Tokyo', value: 'JST-9' },
  { label: 'Australia/Perth', value: 'AWST-8' },
  { label: 'Australia/Sydney', value: 'AEST-10AEDT,M10.1.0,M4.1.0/3' },
  { label: 'Pacific/Auckland', value: 'NZST-12NZDT,M9.5.0,M4.1.0/3' },
  { label: 'Pacific/Honolulu', value: 'HST10' }
])

const factory = async () => {
  global.clearMessages()
  logInfo('DeviceSettingsView.factory()', 'Sending /api/factory')
  global.disabled = true

  try {
    const json = await http.getJson('api/factory')

    if (json.success == true) {
      global.messageSuccess = resolveMessage(json.message_code, json.message)
      createTimeout(() => {
        location.reload(true)
      }, 2000)
    } else {
      global.messageError = resolveMessage(json.message_code, json.message)
      global.disabled = false
    }
  } catch (err) {
    logError('DeviceSettingsView.factory()', err)
    global.messageError = t('device_settings.err_factory_restore')
    global.disabled = false
  }
}

const saveSettings = async () => {
  if (!validateCurrentForm()) return

  await config.saveAll()
}
</script>
