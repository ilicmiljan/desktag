import { drawCharacter, drawRestingPaws } from '../tag/character'
import { createPose } from '../tag/pose'
import type { SceneFrame } from '../tag/scene'
import { drawAt, fillCircle, FULL_CIRCLE, type Point, strokeLine } from '../tag/shapes'
import type { TagScreen } from './screen'

/** Looks up at a running timer. */
export const fiveMinutesScreen: TagScreen = {
  id: 'five',
  groupId: 'soon',

  pose: (time) =>
    createPose({
      headX: -10,
      headTilt: 0.04 + Math.sin(time * 1.5) * 0.03,
      gazeX: 5,
      gazeY: -4,
      mouthWidth: 16,
    }),

  draw(frame) {
    drawCharacter(frame)
    drawRestingPaws(frame)
    drawAt(frame.ctx, { x: 70, y: -46, scale: frame.entrance }, () => drawTimer(frame))
  },
}

function drawTimer({ ctx, palette, time }: SceneFrame) {
  const top = -Math.PI / 2
  const remaining = FULL_CIRCLE * (1 - ((time * 0.12) % 1))
  fillCircle(ctx, 0, 0, 25, palette.object)
  ctx.beginPath()
  ctx.moveTo(0, 0)
  ctx.arc(0, 0, 18.5, top, top + remaining)
  ctx.closePath()
  ctx.fillStyle = palette.accent
  ctx.fill()
  fillCircle(ctx, 0, 0, 4, palette.objectInk)
  const hand: Point[] = [
    [0, 0],
    [Math.sin(remaining) * 13, -Math.cos(remaining) * 13],
  ]
  strokeLine(ctx, hand, 4, palette.objectInk)
}
