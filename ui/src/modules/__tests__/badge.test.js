import { describe, it, expect, beforeEach } from 'vitest'
import * as badge from '@/modules/badge'
import { config } from '@/modules/pinia'

describe('badge', () => {
  beforeEach(() => {
    config.mdns = 'beerdash'
    config.wifi_ssid = 'net'
    config.wifi_ssid2 = ''
    config.brewgraph_token = ''
  })

  it('flags a missing mdns name', () => {
    expect(badge.deviceMdnsBadge()).toBe(0)
    config.mdns = ''
    expect(badge.deviceMdnsBadge()).toBe(1)
    expect(badge.deviceSettingBadge()).toBe(1)
  })

  it('flags missing wifi configuration', () => {
    expect(badge.deviceWifiBadge()).toBe(0)
    config.wifi_ssid = ''
    expect(badge.deviceWifi1Badge()).toBe(1)
    expect(badge.deviceWifi2Badge()).toBe(1)
    expect(badge.deviceWifiBadge()).toBe(1)
  })

  it('sums the device badges', () => {
    config.mdns = ''
    config.wifi_ssid = ''
    expect(badge.deviceBadge()).toBe(2)
  })

  it('flags a missing BrewGraph token', () => {
    expect(badge.kegsBadge()).toBe(1)
    config.brewgraph_token = 'x'
    expect(badge.kegsBadge()).toBe(0)
  })
})
