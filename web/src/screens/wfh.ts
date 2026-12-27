import { drawCharacter, drawRestingPaws } from '../tag/character'
import { createPose } from '../tag/pose'
import { DESK_Y, type SceneFrame, SIDES } from '../tag/scene'
import { fillBox, type Point, strokeLine } from '../tag/shapes'
import type { Status } from './screen'
import { urgentScreen } from './urgent'

/** Smiles from inside a small house. */
export const wfhScreen: Status = {
  id: 'wfh',
  groupId: 'away',
  tapResponse: urgentScreen,

  pose: (time) =>
    createPose({
      headY: 15,
      headTilt: Math.sin(time * 1.5) * 0.04,
      eyeOpen: 0,
      eyeArc: 1,
      mouthY: 22,
      upperLip: 7,
      lowerLip: 7,
    }),

  draw(frame) {
    drawCharacter(frame)
    drawRestingPaws(frame, 40)
    drawHouse(frame)
  },
}

function drawHouse({ ctx, palette, entrance }: SceneFrame) {
  const wallX = 84
  const eavesY = -34
  fillBox(ctx, 42, -94 + (1 - entrance) * 20, 17, 34, 4, palette.accent)
  for (const side of SIDES) {
    const wall: Point[] = [
      [side * wallX, DESK_Y],
      [side * wallX, eavesY],
    ]
    strokeLine(ctx, wall, 9, palette.object)
  }
  const roof: Point[] = [
    [-wallX - 9, eavesY],
    [0, eavesY + (-90 - eavesY) * entrance],
    [wallX + 9, eavesY],
  ]
  strokeLine(ctx, roof, 12, palette.object)
}
