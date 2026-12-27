import { drawCharacter, drawRestingPaws } from '../tag/character'
import { drawSymbol } from '../tag/objects'
import { createPose } from '../tag/pose'
import type { SceneFrame } from '../tag/scene'
import { drawAt, fillBox, fillCircle } from '../tag/shapes'
import type { Status } from './screen'
import { urgentScreen } from './urgent'

/** Slow breathing, from -1 to 1. */
const breathAt = (time: number) => Math.sin(time * 1.3)

/** Sleeps in a nightcap. */
export const goneScreen: Status = {
  id: 'gone',
  groupId: 'away',
  tapResponse: urgentScreen,

  pose: (time) =>
    createPose({
      headY: 7,
      headTilt: -0.06,
      headStretch: 1 + breathAt(time) * 0.03,
      eyeY: 2,
      eyeOpen: 0,
      eyeArc: -1,
      mouthY: 22,
      mouthWidth: 8,
      upperLip: -3,
      lowerLip: 3 + breathAt(time) * 2,
    }),

  draw(frame) {
    drawCharacter(frame, () => drawNightcap(frame))
    drawRestingPaws(frame)
    for (const index of [0, 1, 2]) drawSnore(frame, index)
  },
}

function drawNightcap({ ctx, palette, time }: SceneFrame) {
  ctx.beginPath()
  ctx.moveTo(-50, -45)
  ctx.quadraticCurveTo(-30, -104, 24, -90)
  ctx.quadraticCurveTo(66, -80, 78, -44)
  ctx.quadraticCurveTo(60, -60, 47, -47)
  ctx.closePath()
  ctx.fillStyle = palette.accent
  ctx.fill()
  fillCircle(ctx, 79, -37 + breathAt(time) * 2, 11, palette.object)
  drawAt(ctx, { angle: 0.01 }, () => fillBox(ctx, -57, -56, 112, 18, 9, palette.object))
}

function drawSnore({ ctx, palette, time, entrance }: SceneFrame, index: number) {
  const progress = (time * 0.32 + index / 3) % 1
  const placement = {
    x: -66 - progress * 18 + Math.sin(progress * 6) * 4,
    y: -30 - progress * 52,
    scale: entrance * Math.sin(progress * Math.PI),
    angle: -0.15,
  }
  drawAt(ctx, placement, () => drawSymbol(ctx, 'z', 20 + progress * 16, palette.object))
}
