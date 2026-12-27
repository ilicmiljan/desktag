import { glance } from '../tag/animation'
import { drawCharacter, drawPaw, drawRestingPaw } from '../tag/character'
import { drawHeart } from '../tag/objects'
import { createPose } from '../tag/pose'
import { DESK_Y, type SceneFrame } from '../tag/scene'
import { drawAt, fillBox, strokeRound } from '../tag/shapes'
import { knockedScreen } from './knocked'
import type { Status } from './screen'

/** Looks at you over a steaming mug. */
export const coffeeScreen: Status = {
  id: 'coffee',
  groupId: 'yes',
  tapResponse: knockedScreen,

  pose: (time) =>
    createPose({
      headX: -12,
      headTilt: 0.04 + Math.sin(time * 1.4) * 0.03,
      gazeX: glance(time, 1.6, [10, 10, 0]),
      gazeY: glance(time, 1.6, [8, 8, 0]),
      mouthWidth: 16,
      upperLip: 7,
      lowerLip: 7,
    }),

  draw(frame) {
    drawCharacter(frame)
    drawRestingPaw(frame, -1)
    drawAt(frame.ctx, { x: 66, y: DESK_Y, scale: frame.entrance }, () => drawMug(frame))
    drawPaw(frame, 40, DESK_Y - 9, 0.2)
  },
}

function drawMug(frame: SceneFrame) {
  const { ctx, palette } = frame
  ctx.beginPath()
  ctx.arc(19, -18, 9, -1.6, 1.6)
  strokeRound(ctx, 6, palette.object)
  fillBox(ctx, -20, -35, 40, 35, 9, palette.object)
  drawAt(ctx, { y: -17 }, () => drawHeart(ctx, 8, palette.accent))
  for (const wisp of [0, 1]) drawSteam(frame, wisp)
}

function drawSteam({ ctx, palette, time }: SceneFrame, wisp: number) {
  ctx.beginPath()
  for (let step = 0; step <= 10; step++) {
    const rise = step / 10
    ctx.lineTo(-6 + wisp * 12 + Math.sin(rise * 5 + time * 3 + wisp) * 3, -40 - rise * 17)
  }
  strokeRound(ctx, 4, palette.object)
}
