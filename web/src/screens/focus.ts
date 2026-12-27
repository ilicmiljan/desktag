import { drawCharacter, drawRestingPaws } from '../tag/character'
import { drawHeadband } from '../tag/objects'
import { createPose } from '../tag/pose'
import { type SceneFrame, SIDES } from '../tag/scene'
import { fillBox } from '../tag/shapes'
import { knockedScreen } from './knocked'
import type { Status } from './screen'

/** Nods to music with half-closed eyes. */
export const focusScreen: Status = {
  id: 'focus',
  groupId: 'no',
  tapResponse: knockedScreen,

  pose: (time) =>
    createPose({
      headY: Math.abs(Math.sin(time * 3.2)) * 3,
      headTilt: Math.sin(time * 1.6) * 0.03,
      lidDrop: 0.5,
      gazeY: 4,
      mouthWidth: 13,
      upperLip: 4,
      lowerLip: 4,
      blush: 0.8,
    }),

  draw(frame) {
    drawCharacter(frame, () => drawHeadphones(frame))
    drawRestingPaws(frame, 40)
  },
}

function drawHeadphones({ ctx, palette }: SceneFrame) {
  drawHeadband(ctx, 76, 74, 11, palette.object)
  for (const side of SIDES) {
    fillBox(ctx, side * 76 - 13, -20, 26, 46, 12, palette.object)
    fillBox(ctx, side * 76 - 5, -10, 10, 26, 5, palette.accent)
  }
}
