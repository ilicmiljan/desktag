import { useEffect, useEffectEvent } from 'react'

/** Elements that use the arrow keys themselves, or that should keep focus. */
const IGNORED_TARGETS = 'input, [data-ignore-arrow-keys]'

/** Calls `onStep` with -1 or 1 when the left or right arrow key is pressed. */
export function useArrowKeys(onStep: (step: -1 | 1) => void) {
  const handleKeyDown = useEffectEvent((event: KeyboardEvent) => {
    if (event.key !== 'ArrowLeft' && event.key !== 'ArrowRight') return
    if (event.metaKey || event.ctrlKey || event.altKey || event.shiftKey) return
    if (event.target instanceof Element && event.target.closest(IGNORED_TARGETS)) return
    event.preventDefault()
    onStep(event.key === 'ArrowRight' ? 1 : -1)
  })

  useEffect(() => {
    window.addEventListener('keydown', handleKeyDown)
    return () => window.removeEventListener('keydown', handleKeyDown)
  }, [])
}
