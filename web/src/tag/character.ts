import type { Palette } from './palette'
import { CLOSED_EYE, type Pose } from './pose'
import { DESK_Y, type SceneFrame, type Side, SIDES } from './scene'
import {
  type Context,
  drawAt,
  fillBox,
  fillCircle,
  fillEllipse,
  fillPolygon,
  type Point,
  strokeLine,
  strokeRound,
} from './shapes'

const MOUTH_SEGMENTS = 18
const PAW_DISTANCE = 46

export function drawHead(ctx: Context, color: string) {
  ctx.beginPath()
  ctx.moveTo(-73, 112)
  ctx.lineTo(-71, 4)
  ctx.bezierCurveTo(-70, -44, -42, -66, 0, -66)
  ctx.bezierCurveTo(42, -66, 70, -44, 71, 4)
  ctx.lineTo(73, 112)
  ctx.closePath()
  ctx.fillStyle = color
  ctx.fill()
}

function drawClosedEye(ctx: Context, pose: Pose, width: number, height: number, color: string) {
  const closed = 1 - pose.eyeOpen / CLOSED_EYE
  const thickness = height + (7.5 - height) * closed
  const halfWidth = (width * (1 + 0.16 * closed) - thickness) / 2
  const bend = pose.eyeArc * 13 * closed
  ctx.beginPath()
  ctx.moveTo(-halfWidth, bend * 0.45)
  ctx.quadraticCurveTo(0, -bend * 1.25, halfWidth, bend * 0.45)
  strokeRound(ctx, Math.max(5, thickness), color)
}

function drawOpenEye(ctx: Context, side: Side, pose: Pose, width: number, height: number, palette: Palette) {
  fillBox(ctx, -width / 2, -height / 2, width, height, width / 2, palette.eye)

  if (pose.eyeOpen > 0.5 && pose.lidDrop < 0.4) {
    const drop = pose.lidDrop * height * 0.75
    fillCircle(ctx, -width * 0.16, -height * 0.22 + drop, width * 0.2, palette.eyeHighlight)
    fillCircle(ctx, width * 0.18, height * 0.16 + drop * 0.3, width * 0.1, palette.eyeHighlight)
  }

  if (pose.lidDrop > 0.01) {
    const edge = width / 2 + 3
    const top = -height / 2 - 4
    const bottom = -height / 2 + pose.lidDrop * height
    const tilt = Math.tan(pose.lidTilt) * edge * -side
    const lid: Point[] = [
      [-edge, top],
      [edge, top],
      [edge, bottom + tilt],
      [-edge, bottom - tilt],
    ]
    fillPolygon(ctx, lid, palette.eyelid)
  }
}

function drawEye(ctx: Context, side: Side, pose: Pose, palette: Palette) {
  const scale = side < 0 ? pose.leftEyeScale : pose.rightEyeScale
  const width = pose.eyeWidth * scale
  const height = pose.eyeHeight * scale * pose.eyeOpen
  drawAt(ctx, { x: side * pose.eyeOffset + pose.gazeX, y: pose.eyeY + pose.gazeY }, () => {
    if (pose.eyeOpen < CLOSED_EYE) drawClosedEye(ctx, pose, width, height, palette.eye)
    else drawOpenEye(ctx, side, pose, width, height, palette)
  })
}

function drawBlush(ctx: Context, side: Side, pose: Pose, color: string) {
  const x = side * (pose.eyeOffset + 21) + pose.gazeX * 0.5
  const y = pose.eyeY + 21 + pose.gazeY * 0.5
  fillEllipse(ctx, x, y, 9.5 * pose.blush, 6 * pose.blush, color)
}

function drawBrow(ctx: Context, side: Side, pose: Pose, color: string) {
  // A smaller or larger eye also moves its eyebrow, for a questioning look.
  const lift = side < 0 ? (1 - pose.leftEyeScale) * 30 : (1 - pose.rightEyeScale) * 60
  const tilt = Math.tan(pose.browTilt) * 10 * -side
  const x = side * pose.eyeOffset + pose.gazeX * 0.6
  const y = pose.browY + pose.eyeY + lift
  const brow: Point[] = [
    [x - 9, y - tilt],
    [x + 9, y + tilt],
  ]
  strokeLine(ctx, brow, 5 * pose.browWeight, color)
}

function drawMouth(ctx: Context, pose: Pose, palette: Palette) {
  const centerX = pose.gazeX * 0.35
  const gap = pose.lowerLip - pose.upperLip
  const lipPoint = (step: number, curve: number): Point => {
    const progress = step / MOUTH_SEGMENTS
    const wobble = pose.mouthWobble * Math.sin(progress * Math.PI * 6)
    return [(progress - 0.5) * pose.mouthWidth + centerX, pose.mouthY + curve * 4 * progress * (1 - progress) + wobble]
  }

  ctx.beginPath()
  for (let step = 0; step <= MOUTH_SEGMENTS; step++) ctx.lineTo(...lipPoint(step, pose.upperLip))
  if (Math.abs(gap) > 1) {
    for (let step = MOUTH_SEGMENTS; step >= 0; step--) ctx.lineTo(...lipPoint(step, pose.lowerLip))
    ctx.closePath()
    ctx.fillStyle = palette.eye
    ctx.fill()
  }
  strokeRound(ctx, 4.6, palette.eye)

  if (gap > 9) {
    fillEllipse(ctx, centerX, pose.mouthY + pose.lowerLip * 0.86, pose.mouthWidth * 0.23, gap * 0.2, palette.tongue)
  }
}

/** Draws the head and face. `drawWorn` adds items that move with the head, such as glasses. */
export function drawCharacter({ ctx, pose, palette }: SceneFrame, drawWorn?: () => void) {
  const head = {
    x: pose.headX,
    y: DESK_Y + pose.headY,
    angle: pose.headTilt,
    stretch: pose.headStretch,
    pivotY: DESK_Y,
  }
  drawAt(ctx, head, () => {
    if (palette.head) drawHead(ctx, palette.head)
    if (pose.blush > 0.02) for (const side of SIDES) drawBlush(ctx, side, pose, palette.blush)
    for (const side of SIDES) drawEye(ctx, side, pose, palette)
    if (pose.browWeight > 0.05) for (const side of SIDES) drawBrow(ctx, side, pose, palette.eye)
    drawMouth(ctx, pose, palette)
    drawWorn?.()
  })
}

export function drawPaw({ ctx, palette }: SceneFrame, x: number, y: number, angle = 0) {
  drawAt(ctx, { x, y, angle }, () => fillBox(ctx, -14, -11, 28, 22, 11, palette.paw))
}

/** A paw resting on the desk. It follows the head sideways. */
export function drawRestingPaw(frame: SceneFrame, side: Side, distance = PAW_DISTANCE) {
  drawPaw(frame, side * distance + frame.pose.headX, DESK_Y - 7)
}

export function drawRestingPaws(frame: SceneFrame, distance = PAW_DISTANCE) {
  for (const side of SIDES) drawRestingPaw(frame, side, distance)
}

/** An arm raised from the desk. */
export function drawArm({ ctx, palette }: SceneFrame, shoulderX: number, handX: number, handY: number) {
  const arm: Point[] = [
    [shoulderX, DESK_Y + 14],
    [handX, handY],
  ]
  strokeLine(ctx, arm, 20, palette.paw)
  fillCircle(ctx, handX, handY, 13, palette.paw)
}
