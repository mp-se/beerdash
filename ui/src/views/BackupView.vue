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
    <p class="h3">{{ t('backup.title') }}</p>
    <hr />

    <div class="row">
      <div class="col-md-12">
        <p>{{ t('backup.create_text') }}</p>
      </div>

      <div class="col-md-12">
        <button
          @click="backup"
          type="button"
          class="btn btn-primary w-2"
          data-bs-toggle="tooltip"
          :disabled="global.disabled"
        >
          {{ t('backup.create_button') }}
        </button>
      </div>

      <div class="col-md-12">
        <hr />
      </div>

      <div class="col-md-12">
        <p>{{ t('backup.restore_text') }}</p>
      </div>
    </div>

    <div class="row">
      <form @submit.prevent="restore">
        <div class="col-md-12">
          <BsFileUpload
            name="upload"
            id="upload"
            :label="t('backup.select_file_label')"
            accept=".txt"
            :disabled="global.disabled"
            @change="onFileChange"
          >
          </BsFileUpload>
        </div>

        <div class="col-md-3">
          <p></p>
          <button
            type="submit"
            class="btn btn-primary"
            value="upload"
            data-bs-toggle="tooltip"
            :title="restoreButtonTooltip"
            :disabled="global.disabled || !fileSelected"
          >
            <span
              class="spinner-border spinner-border-sm"
              role="status"
              aria-hidden="true"
              v-show="global.disabled"
            ></span>
            &nbsp;{{ t('backup.restore_button') }}
          </button>
        </div>

        <div v-if="progress > 0" class="col-md-12">
          <p></p>
          <BsProgress :progress="progress"></BsProgress>
        </div>
      </form>
    </div>
  </div>
</template>

<script setup>
import { ref, computed } from 'vue'
import { useI18n } from 'vue-i18n'
import { global, config, getConfigChanges } from '@/modules/pinia'
import { logDebug, logError } from '@mp-se/espframework-ui-components'
import { BsFileUpload, BsProgress } from '@mp-se/espframework-ui-components'

const { t } = useI18n()
const progress = ref(0)
const fileSelected = ref(false)

const restoreButtonTooltip = computed(() => {
  if (global.disabled) {
    return t('backup.tooltip_in_progress')
  } else if (!fileSelected.value) {
    return t('backup.tooltip_select_file')
  } else {
    return t('backup.tooltip_upload')
  }
})

function onFileChange(event) {
  const files = event.target.files
  fileSelected.value = files && files.length > 0
  logDebug('BackupView.onFileChange()', 'File selected:', fileSelected.value)
}

function backup() {
  let backup = {
    meta: {
      version: '0.1.0',
      software: 'BeerDash',
      created: new Date().toISOString().slice(0, 10)
    },
    config: JSON.parse(config.toJson())
  }

  logDebug('BackupView.backup()', backup)

  const s = JSON.stringify(backup, null, 2)
  const name = config.mdns + '.txt'
  download(s, 'text/plain', name)
  global.messageSuccess = t('backup.backup_created', { name })
}

function resetFileInput() {
  const fileElement = document.getElementById('upload')
  if (fileElement) {
    fileElement.value = ''
    fileSelected.value = false
  }
}

function restore() {
  const fileElement = document.getElementById('upload')

  if (fileElement.files.length === 0) {
    global.messageError = t('backup.err_no_file_selected')
  } else {
    global.disabled = true
    logDebug('BackupView.restore()', 'Selected file: ' + fileElement.files[0].name)
    const reader = new FileReader()
    reader.addEventListener('load', function (e) {
      let text = e.target.result
      try {
        const data = JSON.parse(text)
        if (data.meta.software === 'BeerDash' && data.meta.version === '0.1.0') {
          doRestore(data.config)
          resetFileInput()
        } else {
          global.messageError = t('backup.err_unknown_format')
          resetFileInput()
        }
      } catch (error) {
        logError('BackupView.restore()', 'Failed to parse backup file:', error)
        global.messageError = t('backup.err_parse_failed')
        resetFileInput()
      }
    })
    reader.readAsText(fileElement.files[0])
  }
}

function download(content, mimeType, filename) {
  const a = document.createElement('a')
  const blob = new Blob([content], { type: mimeType })
  const url = URL.createObjectURL(blob)
  a.setAttribute('href', url)
  a.setAttribute('download', filename)
  a.click()
}

async function doRestore(json) {
  for (var k in json) {
    config[k] = json[k]
  }

  getConfigChanges()
  const ok = await config.saveAll()
  if (ok) {
    global.messageSuccess = t('backup.restore_success')
  }
}
</script>
