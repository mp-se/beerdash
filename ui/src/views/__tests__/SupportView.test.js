import { describe, it, expect, beforeEach, vi } from 'vitest'
import { mount } from '@vue/test-utils'
import SupportView from '../SupportView.vue'
import { createTestingPinia } from '../../tests/testUtils'

describe('SupportView', () => {
  beforeEach(async () => {
    vi.clearAllMocks()
    const { config, global } = await import('@/modules/pinia')
    global.disabled = false
    global.clearMessages = vi.fn()
    config.sendFilesystemRequest = vi.fn((data, callback) => {
      if (data.command === 'get') callback(true, 'line1\nline2')
      else callback(true)
    })
  })

  const mountView = () => mount(SupportView, { global: { plugins: [createTestingPinia()] } })

  it('renders platform and version badges', () => {
    const text = mountView().text()
    expect(text).toContain('ESP32')
    expect(text).toContain('0.1.0 (42)')
  })

  it('fetches the device logs, latest entry first', async () => {
    const { config } = await import('@/modules/pinia')
    const wrapper = mountView()
    await wrapper.findAll('button')[0].trigger('click')
    expect(config.sendFilesystemRequest).toHaveBeenCalledWith(
      { command: 'get', file: '/error2.log' },
      expect.any(Function)
    )
    expect(wrapper.find('pre').text()).toContain('line2')
  })

  it('erases the device logs', async () => {
    const { config, global } = await import('@/modules/pinia')
    const wrapper = mountView()
    await wrapper.findAll('button')[1].trigger('click')
    expect(config.sendFilesystemRequest).toHaveBeenCalledWith(
      { command: 'del', file: '/error.log' },
      expect.any(Function)
    )
    expect(global.messageSuccess).not.toBe('')
  })

  it('toggles the error help text', async () => {
    const wrapper = mountView()
    expect(wrapper.text()).not.toContain('Common HTTP error codes')
    await wrapper.findAll('button')[2].trigger('click')
    expect(wrapper.text()).toContain('Common HTTP error codes')
  })
})
