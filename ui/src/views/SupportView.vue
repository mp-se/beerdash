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
    <p class="h3">{{ t('support.title') }}</p>
    <hr />
    <div class="row">
      <p>{{ t('support.intro') }}</p>
    </div>
    <div class="row">
      <div class="col-md-4">
        <a
          class="link-primary link-offset-2 link-underline-opacity-25 link-underline-opacity-100-hover"
          href="https://github.com/mp-se/beerdash"
          target="_blank" rel="noopener noreferrer"
          >{{ t('support.link_issues') }}</a
        >
      </div>
      <div class="col-md-4">
        <a
          class="link-primary link-offset-2 link-underline-opacity-25 link-underline-opacity-100-hover"
          href="https://www.homebrewtalk.com/"
          target="_blank" rel="noopener noreferrer"
          >{{ t('support.link_discuss') }}</a
        >
      </div>
    </div>

    <hr />
    <div class="row">
      <div class="col">
        <p>
          {{ t('support.platform_label') }}
          <span class="badge bg-secondary">{{ global.platform }}</span>
          {{ t('support.firmware_label') }}
          <span class="badge bg-secondary">{{ global.app_ver }} ({{ global.app_build }})</span>
          {{ t('support.ui_label') }}
          <span class="badge bg-secondary">{{ global.uiVersion }} ({{ global.uiBuild }})</span>
        </p>
      </div>
    </div>
    <hr />

    <div class="row">
      <div class="col-md-12">
        <button @click="viewLogs" type="button" class="btn btn-primary" :disabled="global.disabled">
          <span
            class="spinner-border spinner-border-sm"
            role="status"
            aria-hidden="true"
            v-show="global.disabled"
          ></span>
          &nbsp;{{ t('support.view_logs') }}</button
        >&nbsp;

        <button
          @click="removeLogs"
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
          &nbsp;{{ t('support.erase_logs') }}</button
        >&nbsp;

        <button
          @click="showHelp = !showHelp"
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
          &nbsp;{{ t('support.toggle_help') }}</button
        >&nbsp;
      </div>
    </div>

    <div class="row">
      <div class="col">
        <p></p>
      </div>
    </div>
    <div class="row">
      <div class="col">
        <pre>{{ logData }}</pre>
      </div>
      <div class="form-text">{{ t('support.log_hint') }}</div>
    </div>

    <div class="row" v-if="showHelp">
      <div class="col-md-12">
        <p></p>
      </div>
      <div class="col-md-12">
        {{ t('support.http_error_title') }}
        <li v-for="key in httpErrorKeys" :key="key">{{ t('support.' + key) }}</li>
        <br />
        {{ t('support.wifi_error_title') }}
        <li v-for="key in wifiErrorKeys" :key="key">{{ t('support.' + key) }}</li>
      </div>
    </div>
  </div>
</template>

<script setup>
import { ref } from 'vue'
import { useI18n } from 'vue-i18n'
import { config, global } from '@/modules/pinia'
import { logDebug } from '@mp-se/espframework-ui-components'

const { t } = useI18n()
const logData = ref('')
const showHelp = ref(false)

const httpErrorKeys = ['http_400', 'http_401', 'http_403', 'http_404']
const wifiErrorKeys = ['wifi_1', 'wifi_4', 'wifi_5', 'wifi_6', 'wifi_7']

function fetchLog(file, callback) {
  const data = {
    command: 'get',
    file: file
  }

  config.sendFilesystemRequest(data, (success, text) => {
    if (success) {
      logDebug('SupportView.fetchLog()', 'Fetching ' + file + ' completed')
      const list = text.split('\n')
      list.forEach((item) => {
        if (item.length) logData.value = item + '\n' + logData.value
      })
      callback(true)
    } else {
      callback(false)
    }
  })
}

function removeLog(file, callback) {
  const data = {
    command: 'del',
    file: file
  }

  config.sendFilesystemRequest(data, (success) => {
    callback(success)
  })
}

function viewLogs() {
  global.clearMessages()
  global.disabled = true
  logData.value = ''

  fetchLog('/error2.log', () => {
    fetchLog('/error.log', () => {
      global.disabled = false
    })
  })
}

function removeLogs() {
  global.clearMessages()
  global.disabled = true
  logData.value = ''

  removeLog('/error2.log', () => {
    removeLog('/error.log', () => {
      global.messageSuccess = t('support.logs_deleted')
      global.disabled = false
    })
  })
}
</script>
