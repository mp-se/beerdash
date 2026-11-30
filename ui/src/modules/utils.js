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
import i18n from '@/modules/i18n'

// Translates a firmware ESPFWK_WEB_ERR message code, falling back to the
// device's raw (English) message text for codes not yet in locales/*.json.
export function resolveMessage(code, fallbackText) {
  const { t, te } = i18n.global
  return code && te(`messages.${code}`) ? t(`messages.${code}`) : fallbackText
}

// Converts a temperature in C (as reported by the device) to the selected unit
export function tempInUnit(tempC, unit) {
  if (tempC === undefined || tempC === null || Number.isNaN(tempC)) return null
  return unit === 'F' ? (tempC * 9) / 5 + 32 : tempC
}

// Formats an age in seconds as a short text, e.g. 45 s / 12 min / 3 h / 2 d
export function formatAge(seconds) {
  if (seconds === undefined || seconds === null || seconds < 0) return ''
  if (seconds < 60) return `${Math.floor(seconds)} s`
  if (seconds < 3600) return `${Math.floor(seconds / 60)} min`
  if (seconds < 86400) return `${Math.floor(seconds / 3600)} h`
  return `${Math.floor(seconds / 86400)} d`
}

// Remaining volume in percent, clamped to 0-100
export function kegPercent(remaining, size) {
  if (!size || size <= 0) return 0
  return Math.min(100, Math.max(0, Math.round((remaining / size) * 100)))
}
