import { drawArm, drawCharacter } from '../tag/character'
import { createPose } from '../tag/pose'
import { SIDES } from '../tag/scene'
import type { TagScreen } from './screen'

/** Jumps with both arms up. */
export const comingScreen: TagScreen = {
  id: 'coming',
  groupId: 'yes',

  pose: (time) =>
    createPose({
      headY: -Math.abs(Math.sin(time * 5)) * 7,
      headTilt: Math.sin(time * 5) * 0.05,
      eyeOpen: 0,
      eyeArc: 1,
      mouthY: 18,
      mouthWidth: 26,
      upperLip: 1,
      lowerLip: 19,
    }),

  draw(frame) {
    drawCharacter(frame)
    for (const side of SIDES) {
      drawArm(frame, side * 64, side * (80 + Math.sin(frame.time * 10) * 6), (1 - frame.entrance) * 40)
    }
  },
}
