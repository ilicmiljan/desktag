#include "SceneAnimator.h"

#include <algorithm>
#include <cmath>

#include "Geometry.h"

namespace {

constexpr float kFaceChangeSeconds = 0.5f;
constexpr float kEntranceDelaySeconds = 0.12f;
constexpr float kEntranceSeconds = 0.4f;

constexpr float kBlinkIntervalSeconds = 3.3f;
constexpr float kBlinkSeconds = 0.16f;
constexpr float kDoubleBlinkDelaySeconds = 0.24f;

float secondsBetween(SceneAnimator::Clock::time_point start, SceneAnimator::Clock::time_point end) {
  return std::chrono::duration<float>(end - start).count();
}

/** Seconds on a running clock. It restarts every hour, because a float is too coarse for smooth motion after days. */
float idleTime(SceneAnimator::Clock::time_point now) {
  return std::chrono::duration<float>(now.time_since_epoch() % std::chrono::hours(1)).count();
}

/** Eases out with a slight overshoot. Accepts progress outside 0 to 1. */
float easeOutBack(float progress) {
  constexpr float kOvershoot = 1.4f;
  const float x = std::clamp(progress, 0.0f, 1.0f) - 1;
  return 1 + (kOvershoot + 1) * x * x * x + kOvershoot * x * x;
}

float eyelidsShut(float elapsed) {
  return elapsed > 0 && elapsed < kBlinkSeconds ? std::sin(elapsed / kBlinkSeconds * kPi) : 0;
}

/** How far the eyes are shut by a blink, from 0 to 1. Every third blink is a double. */
float blinkAmount(float time) {
  const int interval = static_cast<int>(time / kBlinkIntervalSeconds);
  // Looks random, so that the blinks are not regular.
  const float random = std::abs(std::sin(interval * 91.7f));
  const float delay = 0.6f + random * (kBlinkIntervalSeconds - 1.4f);
  const float elapsed = time - interval * kBlinkIntervalSeconds - delay;
  return std::max(eyelidsShut(elapsed), interval % 3 == 0 ? eyelidsShut(elapsed - kDoubleBlinkDelaySeconds) : 0);
}

/** Closes the eyes of an awake character for a moment, every few seconds. */
Pose withBlink(Pose pose, float time) {
  const float amount = blinkAmount(time);
  if (amount == 0 || pose.eyeOpen < Pose::kClosedEye) return pose;
  pose.eyeOpen *= 1 - amount;
  pose.eyeArc = -0.25f;
  return pose;
}

}  // namespace

void SceneAnimator::show(const Scene& scene, Clock::time_point now) {
  if (scene_ == &scene) return;
  scene_ = &scene;
  sceneStartedAt_ = now;
  startPose_ = lastPose_;
}

AnimatedScene SceneAnimator::animate(Clock::time_point now, const Stage& stage) {
  const float time = idleTime(now);
  const float sinceChange = secondsBetween(sceneStartedAt_, now);
  lastPose_ = poseAt(time, sinceChange, stage);
  return {
      .pose = withBlink(*lastPose_, time),
      .time = time,
      .entrance = easeOutBack((sinceChange - kEntranceDelaySeconds) / kEntranceSeconds),
  };
}

Pose SceneAnimator::poseAt(float time, float sinceChange, const Stage& stage) const {
  Pose pose = scene_->pose(time, stage);
  pose.headStretch += std::sin(time * 2) * 0.012f;  // Breathing.
  if (!startPose_ || sinceChange >= kFaceChangeSeconds) return pose;
  return startPose_->blendedWith(pose, easeOutBack(sinceChange / kFaceChangeSeconds));
}
