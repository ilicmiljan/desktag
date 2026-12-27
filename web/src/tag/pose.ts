/** A neutral face. */
const NEUTRAL = {
  headX: 0,
  headY: 0,
  headTilt: 0,
  /** 1 is the normal height. Higher is taller and thinner. */
  headStretch: 1,

  /** Distance of each eye from the middle of the face. */
  eyeOffset: 29,
  eyeY: 0,
  eyeWidth: 25,
  eyeHeight: 34,
  leftEyeScale: 1,
  rightEyeScale: 1,
  /** 1 is open, 0 is closed. */
  eyeOpen: 1,
  /** Curve of closed eyes: 1 is smiling, -1 is asleep. */
  eyeArc: 0,
  /** How much of the eye the upper lid covers, from 0 to 1. */
  lidDrop: 0,
  lidTilt: 0,
  gazeX: 0,
  gazeY: 0,

  mouthY: 25,
  mouthWidth: 18,
  /** Curve of the upper and lower lip. The mouth is open when they differ. */
  upperLip: 6,
  lowerLip: 6,
  mouthWobble: 0,

  blush: 1,
  /** 0 hides the eyebrows, 1 shows them at full weight. */
  browWeight: 0,
  /** Relative to the eyes. */
  browY: -28,
  /** Negative tilts look worried. */
  browTilt: 0,
}

/**
 * A facial expression as plain numbers, so any two can be blended.
 *
 * All artwork uses character units. (0, 0) is the middle of the face, x grows to the right and y grows down.
 * Every panel shows at least x = -100 to 100, and y = -100 down to the desk edge at DESK_Y. A round panel cuts off
 * the upper corners. Tilts are in radians.
 */
export type Pose = typeof NEUTRAL

/** Eyes that are open less than this count as closed. */
export const CLOSED_EYE = 0.3

/** A neutral face with some changes. */
export const createPose = (changes: Partial<Pose>): Pose => ({ ...NEUTRAL, ...changes })

export function blendPoses(from: Pose, to: Pose, amount: number): Pose {
  const blended = { ...to }
  for (const key of Object.keys(to) as (keyof Pose)[]) {
    blended[key] = from[key] + (to[key] - from[key]) * amount
  }
  // The easing overshoots, which would push the eyes past fully open or closed.
  blended.eyeOpen = Math.max(0, Math.min(1, blended.eyeOpen))
  return blended
}
