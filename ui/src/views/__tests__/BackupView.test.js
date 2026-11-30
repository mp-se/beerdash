import { describe, it, expect, beforeEach, vi } from 'vitest'
import { mount } from '@vue/test-utils'
import BackupView from '../BackupView.vue'
import { createTestingPinia } from '../../tests/testUtils'

describe('BackupView', () => {
  beforeEach(async () => {
    vi.clearAllMocks()
    const { config, global } = await import('@/modules/pinia')
    global.disabled = false
    global.clearMessages = vi.fn()
    global.messageSuccess = ''
    global.messageError = ''
    config.mdns = 'beerdash'
    config.toJson = vi.fn(() => JSON.stringify({ mdns: 'beerdash', refresh_interval: 5 }))
    config.saveAll = vi.fn(async () => true)
    URL.createObjectURL = vi.fn(() => 'blob:test')
  })

  const mountView = () =>
    mount(BackupView, { global: { plugins: [createTestingPinia()] }, attachTo: document.body })

  it('creates a backup file and reports success', async () => {
    const { global } = await import('@/modules/pinia')
    const click = vi.spyOn(HTMLAnchorElement.prototype, 'click').mockImplementation(() => {})
    const wrapper = mountView()
    await wrapper.findAll('button')[0].trigger('click')
    expect(click).toHaveBeenCalled()
    expect(global.messageSuccess).toContain('beerdash.txt')
    click.mockRestore()
  })

  it('disables restore until a file is selected', () => {
    const wrapper = mountView()
    expect(wrapper.find('button[type="submit"]').attributes('disabled')).toBeDefined()
  })
})
