import { glance } from '../tag/animation'
import { drawCharacter } from '../tag/character'
import { createPose } from '../tag/pose'
import { DESK_Y, type SceneFrame } from '../tag/scene'
import { drawAt, fillBox } from '../tag/shapes'
import { knockedScreen } from './knocked'
import type { Status } from './screen'

/** Trembles and sweats between two stacks of paper. */
export const deadlineScreen: Status = {
  id: 'deadline',
  groupId: 'no',
  tapResponse: knockedScreen,

  pose: (time) =>
    createPose({
      headX: Math.sin(time * 31) * 0.9,
      eyeOffset: 27,
      eyeY: 2,
      eyeWidth: 21,
      eyeHeight: 25,
      gazeX: glance(time, 0.7, [-7, 7, 0, 7, -7]),
      mouthY: 27,
      mouthWidth: 30,
      upperLip: 0,
      lowerLip: 0,
      mouthWobble: 3 + Math.sin(time * 9),
      blush: 0,
      browWeight: 1,
      browY: -27,
      browTilt: -0.36,
    }),

  draw(frame) {
    drawCharacter(frame)
    drawPaperStack(frame, -73, 6, 0)
    drawPaperStack(frame, 73, 9, 2)
    drawSweatDrop(frame, -50, 0)
    drawSweatDrop(frame, 50, 0.5)
  },
}

/** `sway` makes the stacks lean and move differently. */
function drawPaperStack({ ctx, palette, time, entrance }: SceneFrame, x: number, sheets: number, sway: number) {
  drawAt(ctx, { x, y: DESK_Y, scale: entrance }, () => {
    for (let sheet = 0; sheet < sheets; sheet++) {
      const offset = Math.sin(sheet * 2.4 + sway) * 3 + Math.sin(time * 3 + sway) * sheet * 0.25
      fillBox(ctx, -20 + offset, -8 - sheet * 9, 40, 7.5, 2.5, sheet % 3 === 1 ? palette.objectShade : palette.object)
    }
  })
}

/** `delay` is a part of the fall, from 0 to 1. */
function drawSweatDrop({ ctx, palette, time, entrance }: SceneFrame, x: number, delay: number) {
  const progress = (time * 0.8 + delay) % 1
  drawAt(ctx, { x, y: -46 + progress * 26, scale: entrance * Math.sin(progress * Math.PI) }, () => {
    ctx.beginPath()
    ctx.moveTo(0, -11)
    ctx.bezierCurveTo(3, -4, 7, 0, 7, 4)
    ctx.arc(0, 4, 7, 0, Math.PI)
    ctx.bezierCurveTo(-7, 0, -3, -4, 0, -11)
    ctx.fillStyle = palette.object
    ctx.fill()
  })
}
