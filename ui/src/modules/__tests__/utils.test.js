import { describe, it, expect } from 'vitest'
import { formatAge, kegPercent, resolveMessage, tempInUnit } from '@/modules/utils'

describe('utils', () => {
  it('formatAge returns short texts for each range', () => {
    expect(formatAge(45)).toBe('45 s')
    expect(formatAge(120)).toBe('2 min')
    expect(formatAge(7300)).toBe('2 h')
    expect(formatAge(172800)).toBe('2 d')
  })

  it('formatAge handles missing and negative values', () => {
    expect(formatAge(undefined)).toBe('')
    expect(formatAge(null)).toBe('')
    expect(formatAge(-1)).toBe('')
  })

  it('tempInUnit converts C to F and keeps C', () => {
    expect(tempInUnit(0, 'C')).toBe(0)
    expect(tempInUnit(100, 'F')).toBe(212)
    expect(tempInUnit(undefined, 'C')).toBeNull()
    expect(tempInUnit(NaN, 'F')).toBeNull()
  })

  it('kegPercent is clamped and safe for invalid sizes', () => {
    expect(kegPercent(9.5, 19)).toBe(50)
    expect(kegPercent(30, 19)).toBe(100)
    expect(kegPercent(-1, 19)).toBe(0)
    expect(kegPercent(5, 0)).toBe(0)
  })

  it('resolveMessage translates known codes and falls back to text', () => {
    expect(resolveMessage('RESTARTING', 'x')).toBe('Restarting...')
    expect(resolveMessage('UNKNOWN_CODE', 'fallback')).toBe('fallback')
    expect(resolveMessage(undefined, 'fallback')).toBe('fallback')
  })
})
