#include "Pose.h"

#include <algorithm>
#include <cmath>

Pose Pose::blendedWith(const Pose& target, float amount) const {
  const auto mix = [amount](float from, float to) { return std::lerp(from, to, amount); };
  return {
      .headX = mix(headX, target.headX),
      .headY = mix(headY, target.headY),
      .headTilt = mix(headTilt, target.headTilt),
      .headStretch = mix(headStretch, target.headStretch),
      .eyeOffset = mix(eyeOffset, target.eyeOffset),
      .eyeY = mix(eyeY, target.eyeY),
      .eyeWidth = mix(eyeWidth, target.eyeWidth),
      .eyeHeight = mix(eyeHeight, target.eyeHeight),
      .leftEyeScale = mix(leftEyeScale, target.leftEyeScale),
      .rightEyeScale = mix(rightEyeScale, target.rightEyeScale),
      // Easing can overshoot, which would push the eyes past fully open or closed.
      .eyeOpen = std::clamp(mix(eyeOpen, target.eyeOpen), 0.0f, 1.0f),
      .eyeArc = mix(eyeArc, target.eyeArc),
      .lidDrop = mix(lidDrop, target.lidDrop),
      .lidTilt = mix(lidTilt, target.lidTilt),
      .gazeX = mix(gazeX, target.gazeX),
      .gazeY = mix(gazeY, target.gazeY),
      .mouthY = mix(mouthY, target.mouthY),
      .mouthWidth = mix(mouthWidth, target.mouthWidth),
      .upperLip = mix(upperLip, target.upperLip),
      .lowerLip = mix(lowerLip, target.lowerLip),
      .mouthWobble = mix(mouthWobble, target.mouthWobble),
      .blush = mix(blush, target.blush),
      .browWeight = mix(browWeight, target.browWeight),
      .browY = mix(browY, target.browY),
      .browTilt = mix(browTilt, target.browTilt),
  };
}
