import { act, renderHook } from '@testing-library/react'
import { afterEach, beforeEach, expect, it, vi } from 'vitest'
import { STATUSES } from '../../screens'
import type { ScreenId } from '../../screens/screen'
import { useTagPreview } from './useTagPreview'

beforeEach(() => {
  vi.useFakeTimers()
})
afterEach(() => {
  vi.useRealTimers()
})

function waitSeconds(seconds: number) {
  act(() => {
    vi.advanceTimersByTime(seconds * 1000)
  })
}

/** Selects a status and taps the tag. */
function tapOn(statusId: ScreenId) {
  const { result } = renderHook(() => useTagPreview())
  act(() => result.current.select(statusId))
  act(() => result.current.tap())
  return result
}

it('waits a minute for your reply, then shows the status again', () => {
  const preview = tapOn('busy')

  waitSeconds(59)
  expect(preview.current.shown.id).toBe('knocked')

  waitSeconds(2)
  expect(preview.current.shown.id).toBe('busy')
})

it('shows a late reply for its full five seconds', () => {
  const preview = tapOn('busy')
  waitSeconds(58)
  act(() => preview.current.reply('five'))

  waitSeconds(4)
  expect(preview.current.shown.id).toBe('five')

  waitSeconds(2)
  expect(preview.current.shown.id).toBe('busy')
})

it('shows a new response for its full time when another one was interrupted', () => {
  const preview = tapOn('lunch')
  waitSeconds(4)
  act(() => preview.current.select('meeting'))
  act(() => preview.current.tap())

  waitSeconds(4)

  expect(preview.current.shown.id).toBe('urgentSoon')
})

it.each(STATUSES)('keeps the color of $id when someone taps the tag', ({ id, groupId }) => {
  const preview = tapOn(id)

  expect(preview.current.shownGroupId).toBe(groupId)
})

it('shows a reply in its own color', () => {
  const preview = tapOn('busy')

  act(() => preview.current.reply('five'))

  expect(preview.current.shownGroupId).toBe('soon')
})
