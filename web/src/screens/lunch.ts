import { drawCharacter, drawPaw, drawRestingPaw } from '../tag/character'
import { createPose } from '../tag/pose'
import { DESK_Y, type SceneFrame } from '../tag/scene'
import { drawAt, fillBox, fillCircle } from '../tag/shapes'
import type { Status } from './screen'
import { urgentSoonScreen } from './urgent'

/** Chews happily behind a burger. */
export const lunchScreen: Status = {
  id: 'lunch',
  groupId: 'soon',
  tapResponse: urgentSoonScreen,

  pose(time) {
    const chew = Math.abs(Math.sin(time * 6.5))
    return createPose({
      headX: -14,
      headStretch: 1 - chew * 0.02,
      eyeOpen: 0,
      eyeArc: 1,
      mouthY: 22,
      upperLip: 3,
      lowerLip: 3 + chew * 7,
    })
  },

  draw(frame) {
    const { ctx, time, entrance } = frame
    const lift = Math.abs(Math.sin(time * 3.2)) * 2
    drawCharacter(frame)
    drawRestingPaw(frame, -1)
    drawAt(ctx, { x: 56, y: DESK_Y - 1 - lift * entrance, scale: entrance }, () => drawBurger(frame))
    drawPaw(frame, 32, DESK_Y - 12, -0.5)
  },
}

function drawBurger({ ctx, palette }: SceneFrame) {
  ctx.beginPath()
  ctx.roundRect(-29, -44, 58, 21, [17, 17, 4, 4])
  ctx.fillStyle = palette.object
  ctx.fill()
  fillCircle(ctx, -12, -36, 1.9, palette.objectInk)
  fillCircle(ctx, 2, -39, 1.9, palette.objectInk)
  fillCircle(ctx, 14, -34, 1.9, palette.objectInk)
  fillBox(ctx, -31, -22, 62, 6, 3, palette.accent)
  fillBox(ctx, -28, -15, 56, 7, 3, palette.objectInk)
  fillBox(ctx, -28, -7, 56, 8, 4, palette.object)
}
