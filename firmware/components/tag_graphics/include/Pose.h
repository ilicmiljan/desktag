#pragma once

/**
 * A facial expression as plain numbers, so any two can be blended. The defaults are a neutral face.
 *
 * All artwork uses character units. (0, 0) is the middle of the face, x grows to the right and y grows down.
 * The desk edge is at y = 62. Every panel shows at least x = -100 to 100 and y = -100 to 62, but a round one
 * cuts off the upper corners. Tilts are in radians.
 */
struct Pose {
  /** Eyes that are open less than this count as closed. */
  static constexpr float kClosedEye = 0.3f;

  float headX = 0;
  float headY = 0;
  float headTilt = 0;
  /** 1 is the normal height. Higher is taller and thinner. */
  float headStretch = 1;

  /** Distance of each eye from the middle of the face. */
  float eyeOffset = 29;
  float eyeY = 0;
  float eyeWidth = 25;
  float eyeHeight = 34;
  float leftEyeScale = 1;
  float rightEyeScale = 1;
  /** 1 is open, 0 is closed. */
  float eyeOpen = 1;
  /** Curve of closed eyes: 1 is smiling, -1 is asleep. */
  float eyeArc = 0;
  /** How much of the eye the upper lid covers, from 0 to 1. */
  float lidDrop = 0;
  float lidTilt = 0;
  float gazeX = 0;
  float gazeY = 0;

  float mouthY = 25;
  float mouthWidth = 18;
  /** Curve of the upper and lower lip. The mouth is open when they differ. */
  float upperLip = 6;
  float lowerLip = 6;
  float mouthWobble = 0;

  float blush = 1;
  /** 0 hides the eyebrows, 1 shows them at full weight. */
  float browWeight = 0;
  /** Relative to the eyes. */
  float browY = -28;
  /** Negative tilts look worried. */
  float browTilt = 0;

  /** Blends towards `target`: 0 keeps this pose, 1 gives the target. */
  Pose blendedWith(const Pose& target, float amount) const;

  bool operator==(const Pose&) const = default;
};
