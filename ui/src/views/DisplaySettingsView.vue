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
    <p class="h3">{{ t('display.title') }}</p>
    <hr />

    <form @submit.prevent="save" class="needs-validation" novalidate>
      <div class="row gy-2">
        <div class="col-md-12">
          <BsInputSwitch
            v-model="config.deep_sleep"
            :label="t('display.deep_sleep_label')"
            :help="t('display.deep_sleep_help')"
            :disabled="global.disabled"
          ></BsInputSwitch>
        </div>

        <div class="col-md-6">
          <BsSelect
            v-model="config.layout"
            :options="layoutOptions"
            :label="t('display.layout_label')"
            :help="t('display.layout_help')"
            width=""
            :disabled="global.disabled"
          ></BsSelect>
        </div>

        <div class="col-md-6">
          <BsInputNumber
            v-model="config.refresh_interval"
            unit="min"
            :label="t('display.refresh_label')"
            :help="t('display.refresh_help')"
            min="1"
            max="1440"
            step="1"
            width="5"
            :disabled="global.disabled"
          ></BsInputNumber>
        </div>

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
            &nbsp;{{ t('display.save') }}
          </button>
        </div>
      </div>
    </form>
  </div>
</template>

<script setup>
import { useI18n } from 'vue-i18n'
import { validateCurrentForm } from '@mp-se/espframework-ui-components'
import { global, config } from '@/modules/pinia'

const { t } = useI18n()

// Layouts are numbered, the number is what the firmware stores
const layoutOptions = [{ label: t('display.layout_columns'), value: 0 }]

const save = async () => {
  if (!validateCurrentForm()) return

  await config.saveAll()
}
</script>
