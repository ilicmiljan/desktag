import { drawCharacter, drawPaw } from '../tag/character'
import { drawHeart } from '../tag/objects'
import { createPose } from '../tag/pose'
import { DESK_Y, type SceneFrame, SIDES } from '../tag/scene'
import { drawAt, fillBox } from '../tag/shapes'
import { knockedScreen } from './knocked'
import type { Status } from './screen'

/** Types behind a laptop, eyes on the screen. */
export const busyScreen: Status = {
  id: 'busy',
  groupId: 'no',
  tapResponse: knockedScreen,

  pose: (time) =>
    createPose({
      headY: 2 + Math.abs(Math.sin(time * 9)) * 0.8,
      eyeY: -20,
      eyeHeight: 32,
      lidDrop: 0.27,
      lidTilt: 0.13,
      // Reads line by line.
      gazeX: ((time * 0.7) % 1) * 14 - 7,
      gazeY: 3,
      mouthY: 10,
      mouthWidth: 10,
      upperLip: 0,
      lowerLip: 0,
      blush: 0,
    }),

  draw(frame) {
    drawCharacter(frame)
    drawAt(frame.ctx, { y: DESK_Y, scale: frame.entrance }, () => drawLaptop(frame))
    // The paws type in turn.
    for (const side of SIDES) {
      const lift = Math.max(0, -side * Math.sin(frame.time * 18)) * 5
      drawPaw(frame, side * 60, DESK_Y - 7 - lift)
    }
  },
}

function drawLaptop({ ctx, palette, time }: SceneFrame) {
  const heartSize = 9 + Math.abs(Math.sin(time * 2.2)) * 1.5
  fillBox(ctx, -56, -54, 112, 56, 10, palette.object)
  drawAt(ctx, { y: -27 }, () => drawHeart(ctx, heartSize, palette.accent))
}
