import { useSyncExternalStore } from 'react'

function subscribe(onChange: () => void) {
  // A query only tells when the ratio stops matching, so each change needs a query for the new ratio.
  const changes = new AbortController()
  const watch = () => {
    const query = window.matchMedia(`(resolution: ${window.devicePixelRatio}dppx)`)
    query.addEventListener('change', update, { once: true, signal: changes.signal })
  }
  const update = () => {
    watch()
    onChange()
  }
  watch()
  return () => changes.abort()
}

/** The display's pixel ratio. It changes with the browser zoom and when the window moves to another display. */
export function usePixelRatio() {
  return useSyncExternalStore(
    subscribe,
    () => window.devicePixelRatio,
    () => 1,
  )
}
