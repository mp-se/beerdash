vi.doUnmock('@/modules/configStore')

import { beforeEach, describe, expect, it, vi } from 'vitest'
import { createPinia, setActivePinia } from 'pinia'

const mocks = vi.hoisted(() => ({
  http: { getJson: vi.fn(), postJson: vi.fn(), request: vi.fn(), restart: vi.fn() },
  global: { disabled: false, feature: { kegs_max: 4 }, clearMessages: vi.fn() },
  getConfigChanges: vi.fn(() => ({})),
  saveConfigState: vi.fn()
}))

vi.mock('@/modules/pinia', () => ({
  global: mocks.global,
  saveConfigState: mocks.saveConfigState,
  getConfigChanges: mocks.getConfigChanges
}))

vi.mock('@mp-se/espframework-ui-components', () => ({
  logDebug: vi.fn(),
  logError: vi.fn(),
  logInfo: vi.fn(),
  sharedHttpClient: mocks.http
}))

describe('configStore', () => {
  let store

  beforeEach(async () => {
    setActivePinia(createPinia())
    Object.values(mocks.http).forEach((m) => m.mockReset())
    mocks.global.disabled = false
    mocks.global.messageError = ''
    mocks.global.messageSuccess = ''
    mocks.getConfigChanges.mockReset().mockReturnValue({})
    mocks.saveConfigState.mockReset()
    const module = await import('../configStore')
    store = module.useConfigStore()
  })

  it('load maps config', async () => {
    mocks.http.getJson.mockResolvedValue({
      id: 'abc',
      mdns: 'beerdash',
      temp_unit: 'F',
      dark_mode: true,
      refresh_interval: 30,
      layout: 2,
      deep_sleep: false,
      timezone: 'JST-9',
      brewgraph_token: 'abc'
    })

    expect(await store.load()).toBe(true)
    expect(mocks.http.getJson).toHaveBeenCalledWith('api/config')
    expect(store.mdns).toBe('beerdash')
    expect(store.temp_unit).toBe('F')
    expect(store.refresh_interval).toBe(30)
    expect(store.timezone).toBe('JST-9')
    expect(store.layout).toBe(2)
    expect(store.deep_sleep).toBe(false)
    expect(store.brewgraph_token).toBe('abc')
    expect(mocks.global.disabled).toBe(false)
  })

  it('load handles missing values and failures', async () => {
    mocks.http.getJson.mockResolvedValue({})
    expect(await store.load()).toBe(true)
    expect(store.brewgraph_token).toBe('')
    expect(store.deep_sleep).toBe(true)

    mocks.http.getJson.mockRejectedValue(new Error('fail'))
    expect(await store.load()).toBe(false)
    expect(mocks.global.disabled).toBe(false)
  })

  it('sendConfig skips the request when nothing changed', async () => {
    expect(await store.sendConfig()).toBe(true)
    expect(mocks.http.postJson).not.toHaveBeenCalled()
  })

  it('sendConfig posts only the changes', async () => {
    mocks.getConfigChanges.mockReturnValue({ refresh_interval: 5 })
    mocks.http.postJson.mockResolvedValue({})
    expect(await store.sendConfig()).toBe(true)
    expect(mocks.http.postJson).toHaveBeenCalledWith('api/config', { refresh_interval: 5 })

    mocks.http.postJson.mockRejectedValue(new Error('fail'))
    expect(await store.sendConfig()).toBe(false)
  })

  it('saveAll stores state on success and reports errors', async () => {
    mocks.getConfigChanges.mockReturnValue({ mdns: 'x' })
    mocks.http.postJson.mockResolvedValue({})
    expect(await store.saveAll()).toBe(true)
    expect(mocks.saveConfigState).toHaveBeenCalled()
    expect(mocks.global.messageSuccess).not.toBe('')

    mocks.http.postJson.mockRejectedValue(new Error('fail'))
    expect(await store.saveAll()).toBe(false)
    expect(mocks.global.messageError).not.toBe('')
  })

  it('refreshDisplay reports success and failure', async () => {
    mocks.http.getJson.mockResolvedValue({ success: true, message: 'scheduled' })
    expect(await store.refreshDisplay()).toBe(true)
    expect(mocks.http.getJson).toHaveBeenCalledWith('api/refresh')
    expect(mocks.global.messageSuccess).toBe('scheduled')

    mocks.http.getJson.mockResolvedValue({ success: false, message: 'nope' })
    expect(await store.refreshDisplay()).toBe(false)
    expect(mocks.global.messageError).toBe('nope')

    mocks.http.getJson.mockRejectedValue(new Error('fail'))
    expect(await store.refreshDisplay()).toBe(false)
  })

  it('toJson serializes the config state', () => {
    store.mdns = 'beerdash'
    const json = JSON.parse(store.toJson())
    expect(json.mdns).toBe('beerdash')
  })
})
