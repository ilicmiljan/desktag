import { glance } from '../tag/animation'
import { drawCharacter, drawRestingPaw } from '../tag/character'
import { drawHeadband, drawSpeechBubble } from '../tag/objects'
import { createPose } from '../tag/pose'
import type { SceneFrame } from '../tag/scene'
import { drawAt, fillBox, strokeRound } from '../tag/shapes'
import { knockedScreen } from './knocked'
import type { Status } from './screen'

/** Talks into a headset, with a moving voice bubble. */
export const callScreen: Status = {
  id: 'call',
  groupId: 'no',
  tapResponse: knockedScreen,

  pose: (time) =>
    createPose({
      headTilt: Math.sin(time * 1.9) * 0.04,
      gazeX: glance(time, 2.1, [6, -6, 0]),
      gazeY: -2,
      mouthWidth: 14,
      upperLip: 0,
      lowerLip: 2 + Math.abs(Math.sin(time * 8) * Math.sin(time * 3.1)) * 13,
      blush: 0.5,
    }),

  draw(frame) {
    drawCharacter(frame, () => drawHeadset(frame))
    drawRestingPaw(frame, 1)
    drawAt(frame.ctx, { x: 78, y: -58, scale: frame.entrance }, () => drawVoiceBubble(frame))
  },
}

function drawHeadset({ ctx, palette }: SceneFrame) {
  drawHeadband(ctx, 75, 73, 7, palette.object)
  ctx.beginPath()
  ctx.moveTo(-74, 16)
  ctx.quadraticCurveTo(-68, 48, -30, 42)
  strokeRound(ctx, 5, palette.object)
  fillBox(ctx, -88, -16, 26, 38, 12, palette.object)
  fillBox(ctx, 67, -12, 14, 26, 7, palette.object)
  fillBox(ctx, -36, 35, 18, 13, 6.5, palette.accent)
}

function drawVoiceBubble({ ctx, palette, time }: SceneFrame) {
  drawSpeechBubble(ctx, 44, 32, palette.object)
  for (const bar of [0, 1, 2]) {
    const height = 6 + Math.abs(Math.sin(time * 7 + bar * 1.3)) * 11
    fillBox(ctx, -13 + bar * 10, -height / 2, 6, height, 3, palette.objectInk)
  }
}
