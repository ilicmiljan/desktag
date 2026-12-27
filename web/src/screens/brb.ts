import { glance } from '../tag/animation'
import { drawCharacter } from '../tag/character'
import { createPose } from '../tag/pose'
import type { SceneFrame } from '../tag/scene'
import { type Point, strokeLine } from '../tag/shapes'
import type { Status } from './screen'
import { urgentSoonScreen } from './urgent'

/** Hurries off the edge of the panel, away from the text. */
export const brbScreen: Status = {
  id: 'brb',
  groupId: 'soon',
  tapResponse: urgentSoonScreen,

  pose: (time, { halfWidth, exitSide }) =>
    createPose({
      headX: exitSide * (halfWidth - 34 + Math.sin(time * 3) * 2),
      headY: -Math.abs(Math.sin(time * 6)) * 3,
      headTilt: exitSide * 0.1,
      gazeX: exitSide * glance(time, 1.4, [-9, -9, 6]),
      mouthWidth: 14,
      upperLip: 5,
      lowerLip: 5,
      blush: 0.7,
    }),

  draw(frame) {
    drawCharacter(frame)
    for (const row of [0, 1, 2]) drawSpeedLine(frame, row)
  },
}

function drawSpeedLine({ ctx, palette, stage, time, entrance }: SceneFrame, row: number) {
  const isMiddle = row === 1
  const progress = (time * 1.6 + row * 0.33) % 1
  const x = stage.halfWidth - 122 - progress * 16 - (isMiddle ? 10 : 0)
  const length = (isMiddle ? 44 : 30) * (1 - progress * 0.5) * entrance
  const y = -8 + row * 22
  const line: Point[] = [
    [stage.exitSide * x, y],
    [stage.exitSide * (x - length), y],
  ]
  strokeLine(ctx, line, 6 * entrance, isMiddle ? palette.object : palette.objectShade)
}
