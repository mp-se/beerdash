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
import { ref } from 'vue'
import { createRouter, createWebHistory } from 'vue-router'
import { validateCurrentForm } from '@mp-se/espframework-ui-components'
import * as badge from '@/modules/badge'
import i18n from '@/modules/i18n'
import { global } from '@/modules/pinia'

import HomeView from '@/views/HomeView.vue'
import DisplaySettingsView from '@/views/DisplaySettingsView.vue'
import IntegrationBrewgraphView from '@/views/IntegrationBrewgraphView.vue'
import DeviceSettingsView from '@/views/DeviceSettingsView.vue'
import DeviceWifiView from '@/views/DeviceWifiView.vue'
import DeviceWifi2View from '@/views/DeviceWifi2View.vue'
import AboutView from '@/views/AboutView.vue'
import BackupView from '@/views/BackupView.vue'
import FirmwareView from '@/views/FirmwareView.vue'
import SupportView from '@/views/SupportView.vue'
import SerialView from '@/views/SerialView.vue'
import NotFoundView from '@/views/NotFoundView.vue'

const { t } = i18n.global

const routes = [
  {
    path: '/',
    name: 'home',
    component: HomeView
  },
  {
    path: '/device/display',
    name: 'device-display',
    component: DisplaySettingsView
  },
  {
    path: '/integration/brewgraph',
    name: 'integration-brewgraph',
    component: IntegrationBrewgraphView
  },
  {
    path: '/device/settings',
    name: 'device-settings',
    component: DeviceSettingsView
  },
  {
    path: '/device/wifi',
    name: 'device-wifi',
    component: DeviceWifiView
  },
  {
    path: '/device/wifi2',
    name: 'device-wifi2',
    component: DeviceWifi2View
  },
  {
    path: '/other/backup',
    name: 'backup',
    component: BackupView
  },
  {
    path: '/other/firmware',
    name: 'firmware',
    component: FirmwareView
  },
  {
    path: '/other/support',
    name: 'support',
    component: SupportView
  },
  {
    path: '/other/serial',
    name: 'serial',
    component: SerialView
  },
  {
    path: '/other/about',
    name: 'about',
    component: AboutView
  },
  {
    path: '/:catchAll(.*)',
    name: '404',
    component: NotFoundView
  }
]

const router = createRouter({
  history: createWebHistory(import.meta.env.BASE_URL),
  routes: routes
})

export default router

router.beforeEach(() => {
  if (global.disabled) return false

  if (!validateCurrentForm()) return false

  global.clearMessages()
  return true
})

const items = ref([
  {
    label: t('router.home'),
    icon: 'IconHome',
    path: '/',
    subs: []
  },
  {
    label: t('router.device'),
    icon: 'IconCpu',
    path: '/device',
    badge: badge.deviceBadge,
    subs: [
      {
        label: t('router.device_settings'),
        badge: badge.deviceSettingBadge,
        path: '/device/settings'
      },
      {
        label: t('router.device_display'),
        path: '/device/display'
      },
      {
        label: t('router.device_wifi'),
        badge: badge.deviceWifiBadge,
        path: '/device/wifi'
      }
    ]
  },
  {
    label: t('router.integration'),
    icon: 'IconCloudUpArrow',
    path: '/integration',
    badge: badge.kegsBadge,
    subs: [
      {
        label: t('router.integration_brewgraph'),
        badge: badge.kegsBadge,
        path: '/integration/brewgraph'
      },

    ]
  },
  {
    label: t('router.other'),
    icon: 'IconTools',
    path: '/other',
    subs: [
      {
        label: t('router.other_serial'),
        path: '/other/serial'
      },
      {
        label: t('router.other_backup'),
        path: '/other/backup'
      },
      {
        label: t('router.other_firmware'),
        path: '/other/firmware'
      },
      {
        label: t('router.other_support'),
        path: '/other/support'
      },
      {
        label: t('router.other_about'),
        path: '/other/about'
      }
    ]
  }
])

export { items }
