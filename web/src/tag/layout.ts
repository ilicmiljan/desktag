import { type Board, panelSize, pixelsPerMm } from '../data/boards'
import { BOLD, fontOf, MEDIUM } from './fonts'
import { DESK_Y, type Side } from './scene'
import type { Context } from './shapes'

/** Target height of the small text, readable when standing at the desk. */
const DETAIL_SIZE_MM = 3.5

// In character units.
/** Space above the middle of the face. */
const HEADROOM = 100
/** Space between the desk edge and the text. */
const DESK_MARGIN = 6

type TextStyle = { weight: number; lineHeight: number; baseline: number }

/** Line height and baseline are relative to the font size. */
const HEADLINE_STYLE: TextStyle = { weight: BOLD, lineHeight: 0.94, baseline: 0.8 }
const DETAIL_STYLE: TextStyle = { weight: MEDIUM, lineHeight: 1.12, baseline: 0.86 }

type FittedText = { lines: string[]; fontSize: number }
/** Lines of text with their font and position, in pixels. */
export type TextBlock = { lines: string[]; font: string; lineHeight: number; firstBaseline: number }

export type TagLayout = {
  width: number
  height: number
  character: { x: number; y: number; scale: number; clipWidth: number }
  /** The side without text, where the character can leave. */
  exitSide: Side
  desk: { x: number; width: number }
  textX: number
  textAlign: 'left' | 'center'
  headline: TextBlock
  detail: TextBlock
}

const hasDescender = (text: string) => /[gjpqy]/.test(text)

/** Measures text relative to its font size. */
function createMeasure(ctx: Context, style: TextStyle) {
  ctx.font = fontOf(style.weight, 100)
  return (line: string) => ctx.measureText(line).width / 100
}

/** Every way to break the text into two lines, most even first. */
function twoLineSplits(text: string, measure: (line: string) => number) {
  const words = text.split(' ')
  const widest = (lines: string[]) => Math.max(...lines.map(measure))
  return words
    .slice(1)
    .map((_, index) => [words.slice(0, index + 1).join(' '), words.slice(index + 1).join(' ')])
    .toSorted((a, b) => widest(a) - widest(b))
}

type BoxFit = {
  width: number
  height: number
  maxSize: number
  /** How many times larger the text must get to justify a second line. */
  secondLineGain: number
}

function fitTextInBox(ctx: Context, text: string, style: TextStyle, box: BoxFit): FittedText {
  const measure = createMeasure(ctx, style)
  const sizeOf = (lines: string[]) =>
    Math.min(box.maxSize, box.width / Math.max(...lines.map(measure)), box.height / (lines.length * style.lineHeight))

  const oneLine: FittedText = { lines: [text], fontSize: sizeOf([text]) }
  const [evenSplit] = twoLineSplits(text, measure)
  if (!evenSplit) return oneLine
  const twoLines: FittedText = { lines: evenSplit, fontSize: sizeOf(evenSplit) }
  return twoLines.fontSize > oneLine.fontSize * box.secondLineGain ? twoLines : oneLine
}

type CircleFit = { radius: number; top: number; maxSize: number; allowTwoLines: boolean }

/** Finds the largest text that stays inside the lower half of a round panel. */
function fitTextInCircle(ctx: Context, text: string, style: TextStyle, circle: CircleFit): FittedText {
  const { radius, top, maxSize, allowTwoLines } = circle
  const measure = createMeasure(ctx, style)

  const fitsAt = (widths: number[], size: number) =>
    widths.every((width, index) => {
      const belowMiddle = top + size * (index * style.lineHeight + 0.92) - radius
      const lineSpace = 2 * Math.sqrt(radius * radius - belowMiddle * belowMiddle) - radius * 0.13
      return belowMiddle < radius && width * size <= lineSpace
    })

  const options = [[text], ...(allowTwoLines ? twoLineSplits(text, measure) : [])]
  let best: FittedText = { lines: [text], fontSize: 0 }
  for (const lines of options) {
    const widths = lines.map(measure)
    let size = maxSize
    while (size > 4 && !fitsAt(widths, size)) size -= 0.5
    // Avoid leaving one short word on the second line unless the text gets much larger.
    const hasShortLastLine = widths.length > 1 && widths[1] < widths[0] * 0.5
    if (size > best.fontSize * (hasShortLastLine ? 1.5 : 1.1)) best = { lines, fontSize: size }
  }
  return best
}

const placeText = ({ lines, fontSize }: FittedText, style: TextStyle, top: number): TextBlock => ({
  lines,
  font: fontOf(style.weight, fontSize),
  lineHeight: fontSize * style.lineHeight,
  firstBaseline: top + fontSize * style.baseline,
})

type TagText = { headline: string; detail: string }

function layoutRound(ctx: Context, board: Board, text: TagText): TagLayout {
  const diameter = board.width
  const radius = diameter / 2
  const scale = (diameter * 0.49) / (HEADROOM + DESK_Y)
  const characterY = diameter * 0.04 + HEADROOM * scale
  const textTop = characterY + (DESK_Y + DESK_MARGIN) * scale + diameter * 0.012
  const headlineSpace = diameter * 0.2

  const headline = fitTextInCircle(ctx, text.headline, HEADLINE_STYLE, {
    radius,
    top: textTop,
    maxSize: headlineSpace,
    allowTwoLines: false,
  })
  const headlineTop = textTop + Math.max(0, headlineSpace - headline.fontSize) * 0.45
  const headlineHeight = headline.fontSize * (0.9 + (hasDescender(text.headline) ? 0.1 : 0))
  const detailTop = Math.max(textTop + headlineSpace * 0.93, headlineTop + headlineHeight)
  const detail = fitTextInCircle(ctx, text.detail, DETAIL_STYLE, {
    radius,
    top: detailTop,
    maxSize: DETAIL_SIZE_MM * pixelsPerMm(board),
    allowTwoLines: true,
  })

  return {
    width: diameter,
    height: diameter,
    character: { x: radius, y: characterY, scale, clipWidth: diameter },
    exitSide: 1,
    desk: { x: diameter * 0.05, width: diameter * 0.9 },
    textX: radius,
    textAlign: 'center',
    headline: placeText(headline, HEADLINE_STYLE, headlineTop),
    detail: placeText(detail, DETAIL_STYLE, detailTop),
  }
}

type TextColumn = { width: number; height: number; maxHeadlineSize: number; maxDetailSize: number }

/** Fits both texts above each other. The detail is sized first, and the headline gets the rest. */
function fitTextColumn(ctx: Context, text: TagText, column: TextColumn) {
  const detail = fitTextInBox(ctx, text.detail, DETAIL_STYLE, {
    width: column.width,
    height: column.height * 0.48,
    maxSize: column.maxDetailSize,
    secondLineGain: 1.12,
  })
  const detailHeight = detail.fontSize * detail.lines.length * DETAIL_STYLE.lineHeight

  const headline = fitTextInBox(ctx, text.headline, HEADLINE_STYLE, {
    width: column.width,
    height: (column.height - detailHeight) * 0.94,
    maxSize: column.maxHeadlineSize,
    secondLineGain: 1.3,
  })
  const spaceBelow = hasDescender(headline.lines[headline.lines.length - 1]) ? 0.13 : 0.02
  const headlineHeight = headline.fontSize * (headline.lines.length * HEADLINE_STYLE.lineHeight + spaceBelow)

  return {
    height: headlineHeight + detailHeight,
    placeAt: (top: number) => ({
      headline: placeText(headline, HEADLINE_STYLE, top),
      detail: placeText(detail, DETAIL_STYLE, top + headlineHeight),
    }),
  }
}

/** Text to the right of the character. */
function layoutSideBySide(ctx: Context, board: Board, width: number, height: number, text: TagText): TagLayout {
  const padding = board.cornerRadius * 0.36
  const columnWidth = width * 0.47
  const scale = Math.min((columnWidth - padding * 0.6) / 200, (height - padding * 2) / 176)
  const textX = columnWidth + padding

  const texts = fitTextColumn(ctx, text, {
    width: width - columnWidth - padding * 1.9,
    height: height - padding * 2.4,
    maxHeadlineSize: height * 0.42,
    maxDetailSize: DETAIL_SIZE_MM * pixelsPerMm(board),
  })

  return {
    width,
    height,
    character: { x: padding * 0.5 + columnWidth / 2, y: height / 2 + 17 * scale, scale, clipWidth: textX - 2 },
    exitSide: -1,
    desk: { x: padding * 0.9, width: columnWidth - padding * 0.8 },
    textX,
    textAlign: 'left',
    ...texts.placeAt((height - texts.height) / 2),
  }
}

/** Text below the character. */
function layoutStacked(ctx: Context, board: Board, width: number, height: number, text: TagText): TagLayout {
  const padding = board.cornerRadius * 0.36
  const scale = Math.min(width / 206, (height * 0.56) / 170)

  const texts = fitTextColumn(ctx, text, {
    width: width - padding * 2,
    height: height - (HEADROOM + DESK_Y + DESK_MARGIN) * scale - padding * 1.9,
    maxHeadlineSize: width * 0.39,
    maxDetailSize: DETAIL_SIZE_MM * pixelsPerMm(board),
  })

  // The desk stays at the same height on every screen, so only the character appears to move.
  const characterY = padding * 0.8 + HEADROOM * scale
  const textTop = characterY + (DESK_Y + DESK_MARGIN) * scale
  const freeSpace = Math.max(0, height - padding * 0.8 - textTop - texts.height)

  return {
    width,
    height,
    character: { x: width / 2, y: characterY, scale, clipWidth: width },
    exitSide: 1,
    desk: { x: padding * 0.8, width: width - padding * 1.6 },
    textX: width / 2,
    textAlign: 'center',
    ...texts.placeAt(textTop + freeSpace * 0.46),
  }
}

/** Positions everything on the tag, in panel pixels. */
export function createLayout(ctx: Context, board: Board, upright: boolean, text: TagText): TagLayout {
  if (board.isRound) return layoutRound(ctx, board, text)
  const { width, height } = panelSize(board, upright)
  return width > height
    ? layoutSideBySide(ctx, board, width, height, text)
    : layoutStacked(ctx, board, width, height, text)
}
