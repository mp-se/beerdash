import { describe, it, expect, beforeEach, vi } from 'vitest'
import { mount } from '@vue/test-utils'
import IntegrationBrewgraphView from '../IntegrationBrewgraphView.vue'
import { createTestingPinia } from '../../tests/testUtils'

describe('IntegrationBrewgraphView', () => {
  beforeEach(async () => {
    vi.clearAllMocks()
    const { config, global } = await import('@/modules/pinia')
    global.disabled = false
    global.configChanged = true
    config.brewgraph_token = ''
    config.saveAll = vi.fn(async () => true)
  })

  const mountView = () =>
    mount(IntegrationBrewgraphView, { global: { plugins: [createTestingPinia()] } })

  it('renders the title', () => {
    expect(mountView().text()).toContain('Integration - BrewGraph')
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

  it('keeps only the token when a link is pasted', async () => {
    const { config } = await import('@/modules/pinia')
    const wrapper = mount(IntegrationBrewgraphView, {
      global: {
        plugins: [createTestingPinia()],
        stubs: {
          BsInputText: {
            props: ['modelValue'],
            emits: ['update:modelValue'],
            template:
              '<input :value="modelValue" @input="$emit(\'update:modelValue\', $event.target.value)" />'
          }
        }
      }
    })
    await wrapper.find('input').setValue(' https://display.brewgraph.com/t/abc-123 ')
    expect(config.brewgraph_token).toBe('abc-123')
  })
})
