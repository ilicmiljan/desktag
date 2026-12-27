#pragma once

#include <array>

#include "Painter.h"
#include "Palette.h"
#include "Pose.h"

/** The desk edge, in the character units that Pose explains. */
inline constexpr float kDeskY = 62;

/** Left and right, for things that come in pairs. */
inline constexpr std::array<float, 2> kSides = {-1, 1};

/** The visible space around the character, in character units. */
struct Stage {
  float halfWidth;
  /** The side without text, where the character can leave: -1 is left, 1 is right. */
  float exitSide;
};

/** Everything a scene needs to draw one frame. */
struct SceneFrame {
  Painter& painter;
  const Pose& pose;
  const Palette& palette;
  const Stage& stage;
  /** Seconds on a running clock, for idle movement. */
  float time;
  /** Grows from 0 to 1 as objects appear. Overshoots slightly. */
  float entrance;
};

/** A piece of artwork: how the character looks and moves, and what surrounds it. */
class Scene {
 public:
  virtual ~Scene() = default;

  /** The expression and idle movement at a moment. Breathing and blinking are added to it. */
  virtual Pose pose(float time, const Stage& stage) const = 0;

  /** Draws the character and its surroundings above the desk. */
  virtual void draw(const SceneFrame& frame) const = 0;
};
