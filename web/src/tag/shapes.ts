export type Context = CanvasRenderingContext2D
export type Point = readonly [x: number, y: number]

export const FULL_CIRCLE = Math.PI * 2

export function fillBox(
  ctx: Context,
  x: number,
  y: number,
  width: number,
  height: number,
  radius: number,
  color: string,
) {
  ctx.beginPath()
  ctx.roundRect(x, y, width, height, radius)
  ctx.fillStyle = color
  ctx.fill()
}

export function fillCircle(ctx: Context, x: number, y: number, radius: number, color: string) {
  ctx.beginPath()
  ctx.arc(x, y, radius, 0, FULL_CIRCLE)
  ctx.fillStyle = color
  ctx.fill()
}

export function fillEllipse(ctx: Context, x: number, y: number, radiusX: number, radiusY: number, color: string) {
  ctx.beginPath()
  ctx.ellipse(x, y, radiusX, radiusY, 0, 0, FULL_CIRCLE)
  ctx.fillStyle = color
  ctx.fill()
}

/** Strokes the current path with round ends and corners. */
export function strokeRound(ctx: Context, width: number, color: string) {
  // The canvas ignores a width of 0 and would use the last one.
  if (width <= 0) return
  ctx.lineWidth = width
  ctx.lineCap = 'round'
  ctx.lineJoin = 'round'
  ctx.strokeStyle = color
  ctx.stroke()
}

export function strokeLine(ctx: Context, points: readonly Point[], width: number, color: string) {
  ctx.beginPath()
  for (const [x, y] of points) ctx.lineTo(x, y)
  strokeRound(ctx, width, color)
}

export function fillPolygon(ctx: Context, points: readonly Point[], color: string) {
  ctx.beginPath()
  for (const [x, y] of points) ctx.lineTo(x, y)
  ctx.closePath()
  ctx.fillStyle = color
  ctx.fill()
}

/** Where and how a group of shapes is drawn. */
type Placement = {
  x?: number
  y?: number
  scale?: number
  /** Clockwise, in radians. */
  angle?: number
  /** Above 1 is taller and thinner, below 1 is shorter and wider. */
  stretch?: number
  /** The point (0, pivotY) of the group lands on (x, y). The group turns and stretches around it. */
  pivotY?: number
}

/** Runs `draw` with its coordinates moved, turned and scaled. Skips it when scaled to nothing. */
export function drawAt(ctx: Context, placement: Placement, draw: () => void) {
  const { x = 0, y = 0, scale = 1, angle = 0, stretch = 1, pivotY = 0 } = placement
  if (scale <= 0.01) return
  ctx.save()
  ctx.translate(x, y)
  ctx.rotate(angle)
  ctx.scale(scale * (2 - stretch), scale * stretch)
  ctx.translate(0, -pivotY)
  draw()
  ctx.restore()
}
