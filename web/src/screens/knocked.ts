import { glance } from '../tag/animation'
import { drawCharacter, drawRestingPaws } from '../tag/character'
import { createPose } from '../tag/pose'
import { type SceneFrame, type Side, SIDES } from '../tag/scene'
import { type Point, strokeLine } from '../tag/shapes'
import type { TagScreen } from './screen'

/** The rhythm of the head and the rays, from 0 to 1. */
const beatAt = (time: number) => Math.max(0, Math.sin(time * 5))

/** Looks up with wide eyes. Stays while the tag waits for your reply. */
export const knockedScreen: TagScreen = {
  id: 'knocked',
  groupId: 'yes',

  pose: (time) =>
    createPose({
      headY: -beatAt(time) * 5,
      eyeY: -4,
      eyeWidth: 30,
      eyeHeight: 40,
      gazeX: glance(time, 0.8, [0, -9, 9]),
      mouthY: 30,
      mouthWidth: 11,
      upperLip: -6,
      lowerLip: 7,
      blush: 0.6,
    }),

  draw(frame) {
    drawCharacter(frame)
    drawRestingPaws(frame)
    for (const side of SIDES) {
      for (const angle of [-0.91, -0.55, -0.19]) drawRay(frame, side, angle)
    }
  },
}

function drawRay({ ctx, palette, time, entrance }: SceneFrame, side: Side, angle: number) {
  const inner = 86 + beatAt(time) * 3
  const outer = inner + 9 + beatAt(time) * 5
  const ray: Point[] = [
    [side * Math.cos(angle) * inner, Math.sin(angle) * inner + 10],
    [side * Math.cos(angle) * outer, Math.sin(angle) * outer + 10],
  ]
  strokeLine(ctx, ray, 6 * entrance, palette.object)
}
