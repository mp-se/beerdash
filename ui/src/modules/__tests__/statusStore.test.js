vi.doUnmock('@/modules/statusStore')

import { beforeEach, describe, expect, it, vi } from 'vitest'
import { createPinia, setActivePinia } from 'pinia'

const mocks = vi.hoisted(() => ({ http: { getJson: vi.fn() } }))

vi.mock('@mp-se/espframework-ui-components', () => ({
  logDebug: vi.fn(),
  logError: vi.fn(),
  logInfo: vi.fn(),
  sharedHttpClient: mocks.http
}))

describe('statusStore', () => {
  let store

  beforeEach(async () => {
    setActivePinia(createPinia())
    mocks.http.getJson.mockReset()
    const module = await import('../statusStore')
    store = module.useStatusStore()
  })

  it('initializes with empty kegs', () => {
    expect(store.kegs).toEqual([])
    expect(store.connected).toBe(true)
  })

  it('load maps the status response and converts heap to kb', async () => {
    mocks.http.getJson.mockResolvedValue({
      id: 'abc',
      rssi: -60,
      mdns: 'beerdash',
      wifi_ssid: 'net',
      ip: '10.0.0.2',
      total_heap: 204800,
      free_heap: 102400,
      wifi_setup: false,
      uptime_seconds: 1,
      uptime_minutes: 2,
      uptime_hours: 3,
      uptime_days: 4,
      display_updated_age: 99,
      kegs: [{ index: 0, name: 'IPA', percent: 50 }]
    })

    expect(await store.load()).toBe(true)
    expect(mocks.http.getJson).toHaveBeenCalledWith('api/status')
    expect(store.id).toBe('abc')
    expect(store.total_heap).toBe('200')
    expect(store.free_heap).toBe('100')
    expect(store.display_updated_age).toBe(99)
    expect(store.kegs).toHaveLength(1)
  })

  it('load tolerates a missing kegs array', async () => {
    mocks.http.getJson.mockResolvedValue({ total_heap: 1024, free_heap: 1024 })
    expect(await store.load()).toBe(true)
    expect(store.kegs).toEqual([])
  })

  it('load returns false on error', async () => {
    mocks.http.getJson.mockRejectedValue(new Error('fail'))
    expect(await store.load()).toBe(false)
  })
})
