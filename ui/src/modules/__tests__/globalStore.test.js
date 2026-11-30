vi.doUnmock('@/modules/globalStore')

import { beforeEach, describe, expect, it, vi } from 'vitest'
import { createPinia, setActivePinia } from 'pinia'

const mocks = vi.hoisted(() => ({ http: { getJson: vi.fn() } }))

vi.mock('@mp-se/espframework-ui-components', () => ({
  logDebug: vi.fn(),
  logError: vi.fn(),
  logInfo: vi.fn(),
  sharedHttpClient: mocks.http
}))

describe('globalStore', () => {
  let store

  beforeEach(async () => {
    setActivePinia(createPinia())
    mocks.http.getJson.mockReset()
    const module = await import('../globalStore')
    store = module.useGlobalStore()
  })

  it('message getters follow the message state', () => {
    expect(store.isError).toBe(false)
    store.messageError = 'e'
    store.messageWarning = 'w'
    store.messageSuccess = 's'
    store.messageInfo = 'i'
    expect([store.isError, store.isWarning, store.isSuccess, store.isInfo]).toEqual([
      true,
      true,
      true,
      true
    ])
    store.clearMessages()
    expect(store.isError).toBe(false)
    expect(store.isInfo).toBe(false)
  })

  it('load maps the feature response', async () => {
    mocks.http.getJson.mockResolvedValue({
      board: 'b',
      app_ver: '1.0',
      app_build: 'x',
      platform: 'esp32s3',
      firmware_file: 'Firmware.bin',
      kegs_max: 4
    })
    expect(await store.load()).toBe(true)
    expect(mocks.http.getJson).toHaveBeenCalledWith('api/feature')
    expect(store.board).toBe('B')
    expect(store.platform).toBe('ESP32S3')
    expect(store.firmware_file).toBe('firmware.bin')
    expect(store.feature.kegs_max).toBe(4)
  })

  it('load defaults kegs_max and returns false on error', async () => {
    mocks.http.getJson.mockResolvedValue({
      board: 'b',
      app_ver: '1',
      app_build: 'x',
      platform: 'p',
      firmware_file: 'f'
    })
    expect(await store.load()).toBe(true)
    expect(store.feature.kegs_max).toBe(4)

    mocks.http.getJson.mockRejectedValue(new Error('fail'))
    expect(await store.load()).toBe(false)
  })
})
