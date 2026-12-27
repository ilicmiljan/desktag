import { glance } from '../tag/animation'
import { drawCharacter, drawPaw, drawRestingPaw } from '../tag/character'
import { drawSymbol } from '../tag/objects'
import { createPose } from '../tag/pose'
import { DESK_Y, type SceneFrame } from '../tag/scene'
import { drawAt, fillPolygon, type Point, strokeLine, strokeRound } from '../tag/shapes'
import type { TagScreen } from './screen'

/** Holds an arrow sign that points to someone else. */
export const urgentScreen: TagScreen = {
  id: 'urgent',
  groupId: 'away',

  pose: (time) =>
    createPose({
      headX: -24,
      gazeX: glance(time, 1.2, [10, 10, 0]),
      mouthY: 26,
      mouthWidth: 9,
      upperLip: -4,
      lowerLip: 5,
      blush: 0.5,
    }),

  draw(frame) {
    drawCharacter(frame)
    drawRestingPaw(frame, -1)
    drawAt(frame.ctx, { x: 68, y: DESK_Y, scale: 0.86 * frame.entrance }, () => drawSign(frame))
    drawPaw(frame, 54, DESK_Y - 8, -0.3)
  },
}

/** The same answer in the color of a short absence. */
export const urgentSoonScreen: TagScreen = {
  ...urgentScreen,
  id: 'urgentSoon',
  groupId: 'soon',
}

function drawSign({ ctx, palette, time }: SceneFrame) {
  const post: Point[] = [
    [0, 0],
    [0, -52],
  ]
  const arrow: Point[] = [
    [-27, -16],
    [9, -16],
    [26, 0],
    [9, 16],
    [-27, 16],
  ]
  strokeLine(ctx, post, 7, palette.objectShade)
  drawAt(ctx, { x: Math.abs(Math.sin(time * 3)) * 4, y: -64 }, () => {
    fillPolygon(ctx, arrow, palette.object)
    strokeRound(ctx, 8, palette.object)
    drawSymbol(ctx, '!', 32, palette.objectInk)
  })
}
