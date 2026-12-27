import type { Palette } from './palette'
import type { Pose } from './pose'
import type { Context } from './shapes'

/** The desk edge, in the character units that Pose explains. */
export const DESK_Y = 62

/** Left and right, for things that come in pairs. */
export const SIDES = [-1, 1] as const
export type Side = (typeof SIDES)[number]

/** The visible space around the character, in character units. */
export type Stage = {
  halfWidth: number
  /** The side without text, where the character can leave. */
  exitSide: Side
}

/** Everything a scene needs to draw one frame. */
export type SceneFrame = {
  ctx: Context
  pose: Pose
  palette: Palette
  stage: Stage
  /** Seconds on a running clock, for idle movement. */
  time: number
  /** Grows from 0 to 1 as objects appear. Overshoots slightly. */
  entrance: number
}

/** A piece of artwork: how the character looks and moves, and what surrounds it. */
export type Scene = {
  /** The expression and idle movement at a moment. Breathing and blinking are added to it. */
  pose: (time: number, stage: Stage) => Pose
  /** Draws the character and its surroundings above the desk. */
  draw: (frame: SceneFrame) => void
}
