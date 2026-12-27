#pragma once

#include <functional>

#include "Scene.h"

/** Draws the character of one frame: its head, face, paws and arms. */
class Character {
 public:
  explicit Character(const SceneFrame& frame) : painter_(frame.painter), pose_(frame.pose), palette_(frame.palette) {}

  /** Draws the head and face. `drawWorn` adds items that move with the head, such as glasses. */
  void draw(const std::function<void()>& drawWorn = {}) const;

  void drawPaw(Point center, float angle = 0) const;
  /** A paw resting on the desk. It follows the head sideways. */
  void drawRestingPaw(float x) const;
  void drawRestingPaws(float distance = kPawDistance) const;
  /** An arm raised from the desk. */
  void drawArm(float shoulderX, Point hand) const;

  static void drawHead(Painter& painter, Color color);

  static constexpr float kPawDistance = 46;

 private:
  void drawBlush(float side) const;
  void drawEye(float side) const;
  void drawOpenEye(float side, float width, float height) const;
  void drawClosedEye(float width, float height) const;
  void drawEyelid(float side, float width, float height) const;
  void drawBrow(float side) const;
  void drawMouth() const;

  Painter& painter_;
  const Pose& pose_;
  const Palette& palette_;
};
