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

    <BsMessage v-if="status.kegs.length === 0" :dismissable="false" alert="info">
      {{ t('home.no_kegs') }}
      <router-link class="alert-link" to="/integration/brewgraph">{{ t('home.no_kegs_link') }}</router-link>
    </BsMessage>

    <div class="container overflow-hidden text-center">
      <div class="row gy-4">
        <div v-for="keg in status.kegs" :key="keg.index" class="col-md-4" :data-testid="'keg-' + keg.index">
          <BsCard :header="t('home.keg', { no: keg.index + 1 })" color="info" :title="keg.name">
            <p class="text-center">
              <template v-if="keg.style">{{ keg.style }}<br /></template>
              <template v-if="keg.abv > 0">{{ t('home.abv', { abv: fmt(keg.abv) }) }}<br /></template>
              {{ t('home.remaining', { remaining: fmt(keg.remaining), size: fmt(keg.size) }) }}
              ({{ keg.percent }}%)
              <template v-if="kegTemp(keg) !== null"
                ><br />{{ t('home.temperature', { temp: fmt(kegTemp(keg)), unit: config.temp_unit }) }}</template
              >
              <br />{{ t('home.updated', { age: formatAge(keg.age) }) }}
            </p>
          </BsCard>
        </div>

        <div class="col-md-4">
          <BsCard :header="t('home.display')" :title="t('home.display_title')">
            <p class="text-center">
              {{ t('home.display_updated', { age: formatAge(status.display_updated_age) }) }}
            </p>
            <button
              @click="refresh"
              type="button"
              class="btn btn-outline-primary btn-sm"
              :disabled="global.disabled || status.wifi_setup"
            >
              <span
                class="spinner-border spinner-border-sm"
                role="status"
                aria-hidden="true"
                v-show="global.disabled"
              ></span>
              &nbsp;{{ t('home.refresh_display') }}
            </button>
          </BsCard>
        </div>

        <div class="col-md-4">
          <BsCard :header="t('home.device')" :title="t('home.wifi')">
            <p class="text-center">{{ status.rssi }} dBm - {{ status.wifi_ssid }}</p>
          </BsCard>
        </div>

        <div class="col-md-4">
          <BsCard :header="t('home.device')" :title="t('home.ip_address')">
            <p class="text-center">{{ status.ip }}</p>
          </BsCard>
        </div>

        <div class="col-md-4">
          <BsCard :header="t('home.device')" :title="t('home.memory')">
            <p class="text-center">
              {{ t('home.memory_text', { free: status.free_heap, total: status.total_heap }) }}
            </p>
          </BsCard>
        </div>

        <div class="col-md-4">
          <BsCard :header="t('home.device')" :title="t('home.software_version')">
            <p class="text-center">
              {{
                t('home.software_version_text', {
                  appVer: global.app_ver,
                  appBuild: global.app_build,
                  uiVersion: global.uiVersion,
                  uiBuild: global.uiBuild
                })
              }}
            </p>
          </BsCard>
        </div>

        <div class="col-md-4">
          <BsCard :header="t('home.device')" :title="t('home.platform')">
            <p class="text-center">
              {{ t('home.platform_text') }}<span class="badge bg-secondary">{{ global.platform }}</span
              >{{ t('home.board_text') }}
              <span class="badge bg-secondary">{{ global.board }}</span>
            </p>
          </BsCard>
        </div>

        <div class="col-md-4">
          <BsCard :header="t('home.device')" :title="t('home.id')">
            <p class="text-center">{{ status.id }}</p>
          </BsCard>
        </div>
      </div>
    </div>
  </div>
</template>

<script setup>
import { onBeforeUnmount, onMounted, ref } from 'vue'
import { useI18n } from 'vue-i18n'
import { global, status, config } from '@/modules/pinia'
import { formatAge, tempInUnit } from '@/modules/utils'
import { useTimers } from '@mp-se/espframework-ui-components'

const { t } = useI18n()
const { createInterval, clearManagedInterval } = useTimers()
const polling = ref(null)

const fmt = (v) => Number(v || 0).toFixed(1)

const kegTemp = (keg) => tempInUnit(keg.temp, config.temp_unit)

const refresh = async () => {
  if (await config.refreshDisplay()) await status.load()
}

onMounted(() => {
  polling.value = createInterval(() => status.load(), 30000)
})

onBeforeUnmount(() => {
  clearManagedInterval(polling.value)
})
</script>
