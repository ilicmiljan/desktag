import { describe, expect, it } from 'vitest'
import { getBoard } from '../data/boards'
import { TEXTS } from '../i18n/texts'
import { createLayout, type TagLayout } from './layout'

/** Stands in for the canvas, which can't measure text in tests. Every letter is half as wide as the font size. */
const ctx = {
  font: '',
  measureText(text: string) {
    const [, fontSize] = this.font.split(' ')
    return { width: text.length * parseFloat(fontSize) * 0.5 }
  },
} as CanvasRenderingContext2D

const LONG_TEXT = { headline: 'Out of office', detail: 'Back on Wednesday 13 January' }

const SCREEN_TEXTS = Object.values(TEXTS).flatMap(({ screens }) => Object.values(screens))

const PANELS = [
  { name: 'upright rectangle', board: getBoard('waffle'), upright: true },
  { name: 'sideways rectangle', board: getBoard('waffle'), upright: false },
  { name: 'round panel', board: getBoard('pancake'), upright: true },
]

/** Finds lines that start or end outside the glass, which has rounded corners. */
function findCutOffLines(layout: TagLayout, cornerRadius: number) {
  const isOnGlass = (x: number, y: number) => {
    const nearestX = Math.min(Math.max(x, cornerRadius), layout.width - cornerRadius)
    const nearestY = Math.min(Math.max(y, cornerRadius), layout.height - cornerRadius)
    return Math.hypot(x - nearestX, y - nearestY) <= cornerRadius
  }
  return [layout.headline, layout.detail].flatMap(({ lines, font, firstBaseline, lineHeight }) => {
    ctx.font = font
    return lines.filter((line, index) => {
      const { width } = ctx.measureText(line)
      const left = layout.textAlign === 'center' ? layout.textX - width / 2 : layout.textX
      const baseline = firstBaseline + index * lineHeight
      return !isOnGlass(left, baseline) || !isOnGlass(left + width, baseline)
    })
  })
}

/** The top and the bottom of the letters in every line, from the headline down. */
const listLineEdges = ({ headline, detail }: TagLayout) =>
  [headline, detail].flatMap(({ lines, font, firstBaseline, lineHeight }) => {
    const letterHeight = parseFloat(font.split(' ')[1]) * 0.7
    return lines.flatMap((_, index) => {
      const baseline = firstBaseline + index * lineHeight
      return [baseline - letterHeight, baseline]
    })
  })

describe.each(PANELS)('text on the $name', ({ board, upright }) => {
  it('is never cut off', () => {
    const cutOffLines = [...SCREEN_TEXTS, LONG_TEXT].flatMap((text) =>
      findCutOffLines(createLayout(ctx, board, upright, text), board.cornerRadius),
    )

    expect(cutOffLines).toEqual([])
  })

  it('never runs into the line above', () => {
    for (const text of [...SCREEN_TEXTS, LONG_TEXT]) {
      const edges = listLineEdges(createLayout(ctx, board, upright, text))
      expect(edges).toEqual(edges.toSorted((a, b) => a - b))
    }
  })

  it('goes on two even lines when it is long', () => {
    const { detail } = createLayout(ctx, board, upright, LONG_TEXT)

    expect(detail.lines).toEqual(['Back on Wednesday', '13 January'])
  })
})
