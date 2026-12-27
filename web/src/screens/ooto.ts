import { drawCharacter, drawRestingPaws } from '../tag/character'
import { createPose } from '../tag/pose'
import { type SceneFrame, SIDES } from '../tag/scene'
import { drawAt, fillCircle, FULL_CIRCLE, type Point, strokeLine } from '../tag/shapes'
import type { Status } from './screen'
import { urgentScreen } from './urgent'

/** Relaxes in the sun, and sometimes looks over the sunglasses. */
export const ootoScreen: Status = {
  id: 'ooto',
  groupId: 'away',
  tapResponse: urgentScreen,

  pose: (time) =>
    createPose({
      headTilt: Math.sin(time * 1.3) * 0.05,
      eyeY: -4,
      mouthY: 23,
      mouthWidth: 28,
      upperLip: 3,
      lowerLip: 15,
    }),

  draw(frame) {
    drawAt(frame.ctx, { x: -70, y: -58, scale: frame.entrance }, () => drawSun(frame))
    drawCharacter(frame, () => drawSunglasses(frame))
    drawRestingPaws(frame)
  },
}

function drawSun({ ctx, palette, time }: SceneFrame) {
  for (let ray = 0; ray < 8; ray++) {
    const angle = time * 0.6 + (ray / 8) * FULL_CIRCLE
    const line: Point[] = [
      [Math.cos(angle) * 20, Math.sin(angle) * 20],
      [Math.cos(angle) * 26, Math.sin(angle) * 26],
    ]
    strokeLine(ctx, line, 5, palette.accent)
  }
  fillCircle(ctx, 0, 0, 13.5, palette.accent)
}

/** How far the glasses have slid down. They do so for a moment every six seconds. */
function slipAt(time: number) {
  const elapsed = (time % 6) - 4
  return elapsed > 0 && elapsed < 1.4 ? Math.sin((elapsed / 1.4) * Math.PI) * 20 : 0
}

function drawSunglasses({ ctx, pose, palette, time, entrance }: SceneFrame) {
  const y = pose.eyeY - 1 + slipAt(time) - (1 - entrance) * 60
  const lensColor = palette.head ? palette.eye : palette.object
  const glareColor = palette.head ? palette.eyeHighlight : palette.objectInk

  const bridge: Point[] = [
    [-68, y - 8],
    [68, y - 8],
  ]
  strokeLine(ctx, bridge, 6, lensColor)
  for (const side of SIDES) {
    const x = side * 29
    ctx.beginPath()
    ctx.roundRect(x - 24, y - 17, 48, 35, [8, 8, 17, 17])
    ctx.fillStyle = lensColor
    ctx.fill()
    const glare: Point[] = [
      [x - 11, y + 5],
      [x - 1, y - 8],
    ]
    strokeLine(ctx, glare, 5, glareColor)
  }
}
