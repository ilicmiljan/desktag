import { drawCharacter, drawRestingPaws } from '../tag/character'
import { drawSpeechBubble, drawSymbol } from '../tag/objects'
import { createPose } from '../tag/pose'
import { drawAt } from '../tag/shapes'
import { knockedScreen } from './knocked'
import type { Status } from './screen'

/** Raises an eyebrow next to a question mark. */
export const quickScreen: Status = {
  id: 'quick',
  groupId: 'soon',
  tapResponse: knockedScreen,

  pose: (time) =>
    createPose({
      headX: -8,
      headTilt: 0.05 + Math.sin(time * 1.7) * 0.03,
      leftEyeScale: 0.86,
      rightEyeScale: 1.08,
      gazeX: 5,
      gazeY: -3,
      mouthWidth: 15,
      upperLip: 4,
      lowerLip: 4,
      blush: 0.7,
      browWeight: 1,
      browY: -30,
    }),

  draw(frame) {
    const { ctx, palette, time, entrance } = frame
    drawCharacter(frame)
    drawRestingPaws(frame)
    drawAt(ctx, { x: 72, y: -48 + Math.sin(time * 2.4) * 2, scale: entrance, angle: 0.06 }, () => {
      drawSpeechBubble(ctx, 42, 38, palette.object)
      drawSymbol(ctx, '?', 32, palette.objectInk)
    })
  },
}
