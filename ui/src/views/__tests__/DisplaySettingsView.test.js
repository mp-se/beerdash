import { describe, it, expect, beforeEach, vi } from 'vitest'
import { mount } from '@vue/test-utils'
import DisplaySettingsView from '../DisplaySettingsView.vue'
import { createTestingPinia } from '../../tests/testUtils'

describe('DisplaySettingsView', () => {
  beforeEach(async () => {
    vi.clearAllMocks()
    const { config, global } = await import('@/modules/pinia')
    global.disabled = false
    global.configChanged = true
    config.saveAll = vi.fn(async () => true)
  })

  const mountView = () =>
    mount(DisplaySettingsView, { global: { plugins: [createTestingPinia()] } })

  it('renders the title', () => {
    expect(mountView().text()).toContain('Display')
  })

  it('saves the configuration on submit', async () => {
    const { config } = await import('@/modules/pinia')
    await mountView().find('form').trigger('submit')
    expect(config.saveAll).toHaveBeenCalled()
  })

  it('disables save when nothing has changed', async () => {
    const { global } = await import('@/modules/pinia')
    global.configChanged = false
    expect(mountView().find('button[type="submit"]').attributes('disabled')).toBeDefined()
  })
})
