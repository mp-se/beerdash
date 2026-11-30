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
    <p class="h3">{{ t('about.title') }}</p>
    <hr />

    <p class="fw-normal">
      {{ t('about.intro') }}
    </p>

    <p class="h4">{{ t('about.license_title') }}</p>

    <p class="fw-normal">{{ t('about.license_intro') }}</p>

    <ul>
      <li>
        <strong>{{ t('about.license_opensource_label') }}:</strong>
        {{ t('about.license_opensource_text') }}
      </li>
      <li>
        <strong>{{ t('about.license_commercial_label') }}:</strong>
        {{ t('about.license_commercial_text') }}
      </li>
    </ul>

    <p class="fw-normal">
      {{ t('about.copyright') }}
      <a href="https://github.com/mp-se/beerdash" target="_blank" rel="noopener noreferrer">
        https://github.com/mp-se/beerdash
      </a>
      and
      <a href="https://github.com/mp-se/beerdash-ui" target="_blank" rel="noopener noreferrer">
        https://github.com/mp-se/beerdash-ui
      </a>
    </p>
  </div>
</template>

<script setup>
import { useI18n } from 'vue-i18n'

const { t } = useI18n()
</script>
