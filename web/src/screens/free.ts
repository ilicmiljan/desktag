import { glance } from '../tag/animation'
import { drawArm, drawCharacter, drawRestingPaw } from '../tag/character'
import { createPose } from '../tag/pose'
import { knockedScreen } from './knocked'
import type { Status } from './screen'

/** Bounces happily and waves. */
export const freeScreen: Status = {
  id: 'free',
  groupId: 'yes',
  tapResponse: knockedScreen,

  pose: (time) =>
    createPose({
      headY: -Math.abs(Math.sin(time * 2.6)) * 3,
      headTilt: Math.sin(time * 2.6) * 0.03,
      gazeX: glance(time, 1.9, [0, 0, 7, 0, -7]),
      mouthY: 22,
      mouthWidth: 22,
      upperLip: 1,
      lowerLip: 15,
    }),

  draw(frame) {
    drawCharacter(frame)
    drawRestingPaw(frame, -1)
    drawArm(frame, 62, 80 + Math.sin(frame.time * 9) * 7, 14 + (1 - frame.entrance) * 40)
  },
}
