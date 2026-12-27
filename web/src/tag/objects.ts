import { BOLD, fontOf } from './fonts'
import { type Context, fillBox, fillPolygon, type Point, strokeRound } from './shapes'

// Objects that more than one screen uses. All are drawn around the origin.

export function drawHeart(ctx: Context, size: number, color: string) {
  ctx.beginPath()
  ctx.moveTo(0, size)
  ctx.bezierCurveTo(-size * 1.6, -size * 0.1, -size * 0.8, -size * 1.1, 0, -size * 0.35)
  ctx.bezierCurveTo(size * 0.8, -size * 1.1, size * 1.6, -size * 0.1, 0, size)
  ctx.fillStyle = color
  ctx.fill()
}

/** A bold character, such as "?". */
export function drawSymbol(ctx: Context, symbol: string, size: number, color: string) {
  ctx.font = fontOf(BOLD, size)
  ctx.textAlign = 'center'
  ctx.textBaseline = 'alphabetic'
  ctx.fillStyle = color
  ctx.fillText(symbol, 0, size * 0.35)
}

/** Speech bubble with its tail at the lower left. */
export function drawSpeechBubble(ctx: Context, width: number, height: number, color: string) {
  const left = -width / 2
  const bottom = height / 2
  fillBox(ctx, left, -height / 2, width, height, 13, color)
  const tail: Point[] = [
    [left + 5, bottom - 9],
    [left - 5, bottom + 8],
    [left + 19, bottom - 2],
  ]
  fillPolygon(ctx, tail, color)
}

/** Band over the head, for headphones and headsets. */
export function drawHeadband(ctx: Context, radiusX: number, radiusY: number, width: number, color: string) {
  ctx.beginPath()
  ctx.ellipse(0, 0, radiusX, radiusY, 0, Math.PI * 1.02, Math.PI * 1.98)
  strokeRound(ctx, width, color)
}
