import { useState } from 'react'
import { BOARDS } from '../../data/boards'
import { LOOKS } from '../../tag/palette'
import type { TagView } from '../TagCanvas'

export type ViewSettings = Required<TagView>

export const MIN_FPS = 5
export const MAX_FPS = 60

const STORAGE_KEY = 'desktag-view'
const DEFAULTS: ViewSettings = { board: 'waffle', upright: true, look: 'full-color', fps: 30 }

function loadSettings(): ViewSettings {
  try {
    const stored: Partial<Record<keyof ViewSettings, unknown>> = JSON.parse(localStorage.getItem(STORAGE_KEY) ?? '{}')
    const { board, upright, look, fps } = stored
    return {
      board: BOARDS.find(({ id }) => id === board)?.id ?? DEFAULTS.board,
      upright: typeof upright === 'boolean' ? upright : DEFAULTS.upright,
      look: LOOKS.find((id) => id === look) ?? DEFAULTS.look,
      fps: typeof fps === 'number' && fps >= MIN_FPS && fps <= MAX_FPS ? fps : DEFAULTS.fps,
    }
  } catch {
    return DEFAULTS
  }
}

function saveSettings(view: ViewSettings) {
  try {
    localStorage.setItem(STORAGE_KEY, JSON.stringify(view))
  } catch {
    // The browser can block storage. The preview works without it.
  }
}

/** Board, orientation, look and frame rate, saved in this browser. */
export function useViewSettings() {
  const [view, setView] = useState(loadSettings)

  const updateView = (change: Partial<ViewSettings>) => {
    const newView = { ...view, ...change }
    setView(newView)
    saveSettings(newView)
  }

  return [view, updateView] as const
}
