import { blendPoses, CLOSED_EYE, type Pose } from './pose'
import type { Scene, Stage } from './scene'

const FACE_CHANGE_SECONDS = 0.5
const ENTRANCE_DELAY_SECONDS = 0.12
const ENTRANCE_SECONDS = 0.4

const BLINK_INTERVAL_SECONDS = 3.3
const BLINK_SECONDS = 0.16
const DOUBLE_BLINK_DELAY_SECONDS = 0.24
const GAZE_SHIFT_SECONDS = 0.14

/** A moment in the animation of a screen. */
export type Moment = {
  /** Seconds on a running clock, for idle movement. */
  time: number
  /** Seconds since this screen appeared. */
  sinceChange: number
  /** The pose to change from, if another screen was showing. */
  previousPose: Pose | null
}

/** Holds each value in turn and moves quickly between them, like a glance. */
export function glance(time: number, holdSeconds: number, values: readonly number[]) {
  const holds = time / holdSeconds
  const step = Math.floor(holds)
  const from = values[(step + values.length - 1) % values.length]
  const to = values[step % values.length]
  const progress = Math.min(1, ((holds - step) * holdSeconds) / GAZE_SHIFT_SECONDS)
  return from + (to - from) * progress * (2 - progress)
}

/** Eases out with a slight overshoot. Accepts progress outside 0 to 1. */
function easeOutBack(progress: number) {
  const x = Math.min(1, Math.max(0, progress)) - 1
  return 1 + 2.4 * x * x * x + 1.4 * x * x
}

const eyelidsShut = (elapsed: number) =>
  elapsed > 0 && elapsed < BLINK_SECONDS ? Math.sin((elapsed / BLINK_SECONDS) * Math.PI) : 0

/** How far the eyes are shut by a blink, from 0 to 1. Every third blink is a double. */
function blinkAmount(time: number) {
  const interval = Math.floor(time / BLINK_INTERVAL_SECONDS)
  // Looks random, so that the blinks are not regular.
  const delay = 0.6 + Math.abs(Math.sin(interval * 91.7)) * (BLINK_INTERVAL_SECONDS - 1.4)
  const elapsed = time - interval * BLINK_INTERVAL_SECONDS - delay
  return Math.max(eyelidsShut(elapsed), interval % 3 === 0 ? eyelidsShut(elapsed - DOUBLE_BLINK_DELAY_SECONDS) : 0)
}

/** Closes the eyes of an awake character for a moment, every few seconds. */
export function withBlink(pose: Pose, time: number): Pose {
  const amount = blinkAmount(time)
  if (amount === 0 || pose.eyeOpen < CLOSED_EYE) return pose
  return { ...pose, eyeOpen: pose.eyeOpen * (1 - amount), eyeArc: -0.25 }
}

/** The pose of a scene at one moment, without its blink. */
export function poseAt(scene: Scene, stage: Stage, { time, sinceChange, previousPose }: Moment): Pose {
  const pose = scene.pose(time, stage)
  const breathing = { ...pose, headStretch: pose.headStretch + Math.sin(time * 2) * 0.012 }
  if (!previousPose || sinceChange >= FACE_CHANGE_SECONDS) return breathing
  return blendPoses(previousPose, breathing, easeOutBack(sinceChange / FACE_CHANGE_SECONDS))
}

/** How far new objects have appeared. */
export const entranceAt = (sinceChange: number) =>
  easeOutBack((sinceChange - ENTRANCE_DELAY_SECONDS) / ENTRANCE_SECONDS)
