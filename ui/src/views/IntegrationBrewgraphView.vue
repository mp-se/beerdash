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
    <p class="h3">{{ t('integration_brewgraph.title') }}</p>
    <hr />

    <p>{{ t('integration_brewgraph.intro') }}</p>

    <form @submit.prevent="save" class="needs-validation" novalidate>
      <div class="row gy-2">
        <div class="col-md-12">
          <BsInputText
            v-model="token"
            maxlength="100"
            :label="t('integration_brewgraph.token_label')"
            :help="t('integration_brewgraph.token_help')"
            :disabled="global.disabled"
          ></BsInputText>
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
            &nbsp;{{ t('integration_brewgraph.save') }}
          </button>
        </div>
      </div>
    </form>
  </div>
</template>

<script setup>
import { computed } from 'vue'
import { useI18n } from 'vue-i18n'
import { validateCurrentForm } from '@mp-se/espframework-ui-components'
import { global, config } from '@/modules/pinia'

const { t } = useI18n()

// The token is the last part of the public tap list link, accept a pasted link as well
const token = computed({
  get: () => config.brewgraph_token,
  set: (value) => {
    config.brewgraph_token = value ? value.trim().split('/').pop() : ''
  }
})

const save = async () => {
  if (!validateCurrentForm()) return

  await config.saveAll()
}
</script>
