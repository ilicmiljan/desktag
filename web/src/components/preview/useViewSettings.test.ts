import { act, renderHook } from '@testing-library/react'
import { afterEach, beforeEach, expect, it, vi } from 'vitest'
import { useViewSettings, type ViewSettings } from './useViewSettings'

const STORAGE_KEY = 'desktag-view'
const DEFAULTS: ViewSettings = { board: 'waffle', upright: true, look: 'full-color', fps: 30 }
const CHOSEN: ViewSettings = { board: 'pancake', upright: false, look: 'face-only', fps: 60 }

const visit = () => renderHook(() => useViewSettings())

beforeEach(() => localStorage.clear())
afterEach(() => {
  vi.restoreAllMocks()
})

it('remembers your settings for the next visit', () => {
  const firstVisit = visit()
  const [, updateView] = firstVisit.result.current
  act(() => updateView(CHOSEN))
  firstVisit.unmount()

  const [view] = visit().result.current
  expect(view).toEqual(CHOSEN)
})

it('saves nothing until you change a setting', () => {
  visit()

  expect(localStorage.getItem(STORAGE_KEY)).toBeNull()
})

// An older version of the website can leave these behind.
it.each([
  { problem: 'a board that no longer exists', setting: 'board', saved: 'square' },
  { problem: 'a look that no longer exists', setting: 'look', saved: 'neon' },
  { problem: 'a frame rate that is too high', setting: 'fps', saved: 120 },
  { problem: 'a missing orientation', setting: 'upright', saved: undefined },
] as const)('replaces $problem and keeps your other settings', ({ setting, saved }) => {
  localStorage.setItem(STORAGE_KEY, JSON.stringify({ ...CHOSEN, [setting]: saved }))

  const [view] = visit().result.current

  expect(view).toEqual({ ...CHOSEN, [setting]: DEFAULTS[setting] })
})

it('works without saved settings when the browser blocks storage', () => {
  vi.spyOn(window, 'localStorage', 'get').mockImplementation(() => {
    throw new DOMException('Access is denied', 'SecurityError')
  })
  const { result } = visit()
  const [, updateView] = result.current

  act(() => updateView({ look: 'face-only' }))

  expect(result.current[0]).toEqual({ ...DEFAULTS, look: 'face-only' })
})
