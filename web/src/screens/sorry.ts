import { drawCharacter } from '../tag/character'
import { createPose } from '../tag/pose'
import { DESK_Y, SIDES } from '../tag/scene'
import { drawAt, fillBox } from '../tag/shapes'
import type { TagScreen } from './screen'

const nodAt = (time: number) => Math.sin(time * 2.8)

/** Nods with big eyes and paws pressed together. */
export const sorryScreen: TagScreen = {
  id: 'sorry',
  groupId: 'no',

  pose: (time) =>
    createPose({
      headY: 3 + nodAt(time),
      headTilt: Math.sin(time * 1.4) * 0.05,
      eyeOffset: 31,
      eyeWidth: 31,
      eyeHeight: 37,
      gazeY: -3,
      mouthY: 27,
      mouthWidth: 12,
      upperLip: -4,
      lowerLip: -4,
      browWeight: 1,
      browY: -30,
      browTilt: -0.34,
    }),

  draw(frame) {
    const { ctx, palette, time } = frame
    drawCharacter(frame)
    for (const side of SIDES) {
      drawAt(ctx, { x: side * 8.5, y: DESK_Y + 4, angle: side * -0.09 }, () =>
        fillBox(ctx, -7.5, -27 + nodAt(time) * 1.5, 15, 40, 7.5, palette.paw),
      )
    }
  },
}
