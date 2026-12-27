import { glance } from '../tag/animation'
import { drawCharacter, drawHead } from '../tag/character'
import { createPose } from '../tag/pose'
import { DESK_Y, type SceneFrame, type Side, SIDES } from '../tag/scene'
import { drawAt, fillBox, type Point, strokeLine } from '../tag/shapes'
import type { Status } from './screen'
import { urgentSoonScreen } from './urgent'

const TURN_SECONDS = 1.7
const SPEAKERS = ['left', 'right', 'character', 'right'] as const

const speakerAt = (time: number) => SPEAKERS[Math.floor(time / TURN_SECONDS) % SPEAKERS.length]

/** Sits between two colleagues who take turns speaking. */
export const meetingScreen: Status = {
  id: 'meeting',
  groupId: 'soon',
  tapResponse: urgentSoonScreen,

  pose(time) {
    const isSpeaking = speakerAt(time) === 'character'
    return createPose({
      headY: 6,
      eyeOffset: 22,
      eyeWidth: 20,
      eyeHeight: 28,
      // Looks at whoever is speaking.
      gazeX: glance(time, TURN_SECONDS, [-9, 9, 0, 9]),
      mouthY: 23,
      mouthWidth: 12,
      upperLip: 4,
      lowerLip: 4 + (isSpeaking ? Math.abs(Math.sin(time * 9)) * 7 : 0),
      blush: 0.6,
    })
  },

  draw(frame) {
    const speaker = speakerAt(frame.time)
    drawColleague(frame, -1, speaker === 'left')
    drawColleague(frame, 1, speaker === 'right')
    drawAt(frame.ctx, { y: DESK_Y, scale: 0.68, pivotY: DESK_Y }, () => drawCharacter(frame))
  },
}

function drawColleague({ ctx, palette, time, entrance }: SceneFrame, side: Side, isSpeaking: boolean) {
  const gaze = side * -8
  const bounce = isSpeaking ? Math.abs(Math.sin(time * 9)) * 3 : 0
  const featureColor = palette.head ? palette.eye : palette.colleague
  const mouth: Point[] = [
    [gaze - 6, 12],
    [gaze, isSpeaking ? 17 : 14],
    [gaze + 6, 12],
  ]
  drawAt(ctx, { x: side * 69, y: DESK_Y, scale: 0.56 * entrance, pivotY: DESK_Y + bounce }, () => {
    if (palette.head) drawHead(ctx, palette.colleague)
    for (const eyeSide of SIDES) fillBox(ctx, eyeSide * 19 - 8 + gaze, -28, 16, 23, 8, featureColor)
    strokeLine(ctx, mouth, 5, featureColor)
  })
}
