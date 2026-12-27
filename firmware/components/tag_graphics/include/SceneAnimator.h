#pragma once

#include <chrono>
#include <optional>

#include "Pose.h"
#include "Scene.h"

/** A scene at one moment. */
struct AnimatedScene {
  Pose pose;
  /** Seconds on a running clock, for idle movement. */
  float time;
  /** Grows from 0 to 1 as objects appear. Overshoots slightly. */
  float entrance;
};

/** Moves from one scene to the next, and keeps the character breathing and blinking. */
class SceneAnimator {
 public:
  using Clock = std::chrono::steady_clock;

  /** Starts moving to another scene, which must outlive the animator. Does nothing when it is already showing. */
  void show(const Scene& scene, Clock::time_point now);

  /** The scene at this moment. Call show() first. */
  AnimatedScene animate(Clock::time_point now, const Stage& stage);

  const Scene& scene() const { return *scene_; }

 private:
  Pose poseAt(float time, float sinceChange, const Stage& stage) const;

  const Scene* scene_ = nullptr;
  Clock::time_point sceneStartedAt_;
  /** The latest pose, without its blink. */
  std::optional<Pose> lastPose_;
  /** The pose when the scene changed. The face moves from here to the new scene. */
  std::optional<Pose> startPose_;
};
