import { describe, it, expect, beforeEach, vi } from 'vitest'
import { mount } from '@vue/test-utils'
import HomeView from '../HomeView.vue'
import { createTestingPinia } from '../../tests/testUtils'

describe('HomeView', () => {
  beforeEach(async () => {
    vi.clearAllMocks()
    const { status, config, global } = await import('@/modules/pinia')
    global.disabled = false
    config.temp_unit = 'C'
    status.wifi_setup = false
    status.display_updated_age = 120
    status.kegs = [
      {
        index: 0,
        name: 'Pale Ale',
        style: 'APA',
        abv: 5.4,
        size: 19,
        remaining: 14.2,
        percent: 75,
        temp: 4
      },
      { index: 1, name: 'Stout', style: '', abv: 0, size: 19, remaining: 2, percent: 10 }
    ]
    status.load = vi.fn(async () => true)
    config.refreshDisplay = vi.fn(async () => true)
  })

  const mountView = () =>
    mount(HomeView, {
      global: {
        plugins: [createTestingPinia()],
        stubs: {
          BsMessage: { template: '<div><slot /></div>' },
          BsCard: {
            props: ['header', 'title'],
            template: '<div class="bs-card"><h6>{{ header }}</h6><h5>{{ title }}</h5><slot /></div>'
          }
        }
      }
    })

  it('renders a card per keg with name, volume and percent', () => {
    const wrapper = mountView()
    expect(wrapper.find('[data-testid="keg-0"]').text()).toContain('Pale Ale')
    expect(wrapper.find('[data-testid="keg-0"]').text()).toContain('14.2 of 19.0 L')
    expect(wrapper.find('[data-testid="keg-0"]').text()).toContain('75%')
    expect(wrapper.find('[data-testid="keg-0"]').text()).toContain('5.4% ABV')
    expect(wrapper.find('[data-testid="keg-1"]').text()).toContain('Stout')
    expect(wrapper.find('[data-testid="keg-1"]').text()).not.toContain('ABV')
  })

  it('shows temperature in the selected unit', async () => {
    const { config } = await import('@/modules/pinia')
    config.temp_unit = 'F'
    const wrapper = mountView()
    expect(wrapper.find('[data-testid="keg-0"]').text()).toContain('39.2 °F')
  })

  it('shows an info message when no kegs are reported', async () => {
    const { status } = await import('@/modules/pinia')
    status.kegs = []
    const wrapper = mountView()
    expect(wrapper.text()).toContain('No kegs are reported')
  })

  it('refresh button requests a display refresh and reloads status', async () => {
    const { status, config } = await import('@/modules/pinia')
    const wrapper = mountView()
    await wrapper.find('button').trigger('click')
    await Promise.resolve()
    expect(config.refreshDisplay).toHaveBeenCalled()
    expect(status.load).toHaveBeenCalled()
  })

  it('disables the refresh button in wifi setup mode', async () => {
    const { status } = await import('@/modules/pinia')
    status.wifi_setup = true
    const wrapper = mountView()
    expect(wrapper.find('button').attributes('disabled')).toBeDefined()
  })
})
