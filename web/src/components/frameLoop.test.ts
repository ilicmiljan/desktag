import { afterEach, beforeEach, expect, it, vi } from 'vitest'
import { animate } from './frameLoop'

// Fake timers also stand in for the display, which then refreshes about 60 times per second.
beforeEach(() => {
  vi.useFakeTimers()
})
afterEach(() => {
  vi.useRealTimers()
})

it('draws 25 frames per second on average, however long the page has been open', () => {
  vi.advanceTimersByTime(60_000)
  const draw = vi.fn()
  const stop = animate(25, draw)

  vi.advanceTimersByTime(10_000)
  stop()

  expect(draw.mock.calls.length / 10).toBeCloseTo(25, 0)
})

it('keeps the other animations running when one stops', () => {
  const stopped = vi.fn()
  const running = vi.fn()
  const stopFirst = animate(30, stopped)
  const stopSecond = animate(30, running)

  stopFirst()
  vi.advanceTimersByTime(1000)
  stopSecond()

  expect(stopped).not.toHaveBeenCalled()
  expect(running).toHaveBeenCalled()
})
