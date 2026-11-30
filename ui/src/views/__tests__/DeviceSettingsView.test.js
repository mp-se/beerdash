import { describe, it, expect, beforeEach, vi } from 'vitest'
import { mount } from '@vue/test-utils'
import DeviceSettingsView from '../DeviceSettingsView.vue'
import { createTestingPinia } from '../../tests/testUtils'

describe('DeviceSettingsView', () => {
  beforeEach(async () => {
    vi.clearAllMocks()
    const { config, global } = await import('@/modules/pinia')
    global.disabled = false
    global.configChanged = true
    config.mdns = 'beerdash'
    config.saveAll = vi.fn(async () => true)
    config.restart = vi.fn(async () => true)
  })

  const mountView = () =>
    mount(DeviceSettingsView, {
      global: { plugins: [createTestingPinia()], stubs: { BsMessage: { template: '<div><slot /></div>' } } }
    })

  it('renders without the mdns warning when mdns is set', () => {
    const wrapper = mountView()
    expect(wrapper.text()).toContain('Device - Settings')
    expect(wrapper.html()).not.toContain('You need to define a mdns name')
  })

  it('shows the mdns warning when mdns is blank', async () => {
    const { config } = await import('@/modules/pinia')
    config.mdns = ''
    expect(mountView().html()).toContain('You need to define a mdns name')
  })

  it('saves the configuration on submit', async () => {
    const { config } = await import('@/modules/pinia')
    await mountView().find('form').trigger('submit')
    expect(config.saveAll).toHaveBeenCalled()
  })

  it('restarts the device', async () => {
    const { config } = await import('@/modules/pinia')
    const buttons = mountView().findAll('button')
    await buttons[1].trigger('click')
    expect(config.restart).toHaveBeenCalled()
  })

  it('requests a factory reset from the device', async () => {
    const { sharedHttpClient } = await import('@mp-se/espframework-ui-components')
    sharedHttpClient.getJson.mockResolvedValueOnce({ success: false, message: 'no' })
    const buttons = mountView().findAll('button')
    await buttons[2].trigger('click')
    await Promise.resolve()
    expect(sharedHttpClient.getJson).toHaveBeenCalledWith('api/factory')
  })
})
