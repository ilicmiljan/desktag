import { entranceAt, type Moment, poseAt, withBlink } from './animation'
import type { TagLayout, TextBlock } from './layout'
import type { Palette } from './palette'
import type { Pose } from './pose'
import { DESK_Y, type Scene } from './scene'
import { type Context, drawAt, fillBox } from './shapes'

/** In character units. */
const DESK_THICKNESS = 6.5

type TagContent = { scene: Scene; layout: TagLayout; palette: Palette }

function drawText(ctx: Context, layout: TagLayout, block: TextBlock, color: string) {
  ctx.font = block.font
  ctx.textAlign = layout.textAlign
  ctx.textBaseline = 'alphabetic'
  ctx.fillStyle = color
  block.lines.forEach((line, index) => ctx.fillText(line, layout.textX, block.firstBaseline + index * block.lineHeight))
}

/** Draws one frame in panel pixels and returns the pose, so the next screen can change from it. */
export function drawTag(ctx: Context, { scene, layout, palette }: TagContent, moment: Moment): Pose {
  const { character, desk } = layout
  const { time, sinceChange } = moment
  const deskY = character.y + DESK_Y * character.scale
  const stage = { halfWidth: character.x / character.scale, exitSide: layout.exitSide }
  const pose = poseAt(scene, stage, moment)

  ctx.fillStyle = palette.background
  ctx.fillRect(0, 0, layout.width, layout.height)

  ctx.save()
  ctx.beginPath()
  ctx.rect(0, 0, character.clipWidth, deskY)
  ctx.clip()
  drawAt(ctx, character, () =>
    scene.draw({ ctx, pose: withBlink(pose, time), palette, stage, time, entrance: entranceAt(sinceChange) }),
  )
  ctx.restore()

  const deskThickness = DESK_THICKNESS * character.scale
  // Half a pixel higher, to cover the soft edge of the clipped scene.
  fillBox(ctx, desk.x, deskY - 0.5, desk.width, deskThickness, deskThickness / 2, palette.desk)
  drawText(ctx, layout, layout.headline, palette.headline)
  drawText(ctx, layout, layout.detail, palette.detail)
  return pose
}
