import type { Group } from '../data/groups'

export const LOOKS = ['character', 'face-only', 'full-color'] as const
export type Look = (typeof LOOKS)[number]

export type Palette = {
  background: string
  /** Null when the look has no head shape. */
  head: string | null
  /** Color behind the eyes, used to paint the eyelids. */
  eyelid: string
  eye: string
  eyeHighlight: string
  blush: string
  tongue: string
  paw: string
  desk: string
  colleague: string
  object: string
  objectShade: string
  objectInk: string
  accent: string
  headline: string
  detail: string
}

const WHITE = '#FFFFFF'
const BLACK = '#000000'
const TONGUE = '#FF7D8E'

/** Reads red, green or blue (index 0 to 2) from a #RRGGBB color. */
const parseChannel = (hex: string, index: number) => parseInt(hex.slice(1 + index * 2, 3 + index * 2), 16)

function mixColors(from: string, to: string, amount: number) {
  const mixed = [0, 1, 2].map((index) => {
    const start = parseChannel(from, index)
    const value = Math.round(start + (parseChannel(to, index) - start) * amount)
    return value.toString(16).padStart(2, '0')
  })
  return `#${mixed.join('')}`
}

export function createPalette({ base, ink, blush, accent }: Group, look: Look): Palette {
  // The character on black. The other looks change only what differs.
  const palette: Palette = {
    background: BLACK,
    head: base,
    eyelid: base,
    eye: ink,
    eyeHighlight: WHITE,
    blush,
    tongue: TONGUE,
    paw: mixColors(base, WHITE, 0.34),
    desk: mixColors(base, BLACK, 0.6),
    colleague: mixColors(base, BLACK, 0.3),
    object: WHITE,
    objectShade: mixColors(base, WHITE, 0.6),
    objectInk: ink,
    accent,
    headline: base,
    detail: WHITE,
  }

  switch (look) {
    case 'character':
      return palette
    case 'face-only':
      return {
        ...palette,
        head: null,
        eyelid: BLACK,
        eye: base,
        blush: mixColors(base, BLACK, 0.62),
        paw: base,
        colleague: mixColors(base, BLACK, 0.5),
        objectShade: mixColors(base, WHITE, 0.35),
      }
    case 'full-color': {
      const head = mixColors(base, WHITE, 0.26)
      return {
        ...palette,
        background: base,
        head,
        eyelid: head,
        paw: mixColors(base, WHITE, 0.58),
        desk: ink,
        colleague: mixColors(base, ink, 0.28),
        objectShade: mixColors(base, WHITE, 0.7),
        headline: ink,
        detail: ink,
      }
    }
  }
}
