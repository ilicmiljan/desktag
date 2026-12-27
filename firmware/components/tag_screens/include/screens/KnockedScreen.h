#pragma once

#include <Character.h>
#include <Motion.h>

#include <algorithm>
#include <cmath>

#include "Screen.h"

/** Looks up with wide eyes. */
class KnockedScreen final : public Screen {
 public:
  constexpr KnockedScreen()
      : Screen({
            .id = "knocked",
            .headline = "Knocked!",
            .detail = "Let me check",
        }) {}

  Pose pose(float time, const Stage&) const override {
    return {
        .headY = -beat(time) * 5,
        .eyeY = -4,
        .eyeWidth = 30,
        .eyeHeight = 40,
        .gazeX = glance(time, 0.8f, {0, -9, 9}),
        .mouthY = 30,
        .mouthWidth = 11,
        .upperLip = -6,
        .lowerLip = 7,
        .blush = 0.6f,
    };
  }

  void draw(const SceneFrame& frame) const override {
    const Character character(frame);
    character.draw();
    character.drawRestingPaws();
    for (const float side : kSides) {
      for (const float angle : {-0.91f, -0.55f, -0.19f}) drawRay(frame, side, angle);
    }
  }

 private:
  /** The rhythm of the head and the rays, from 0 to 1. */
  static float beat(float time) { return std::max(0.0f, std::sin(time * 5)); }

  static void drawRay(const SceneFrame& frame, float side, float angle) {
    const float inner = 86 + beat(frame.time) * 3;
    const float outer = inner + 9 + beat(frame.time) * 5;
    const auto pointAt = [&](float distance) {
      return Point{side * std::cos(angle) * distance, std::sin(angle) * distance + 10};
    };
    frame.painter.stroke({pointAt(inner), pointAt(outer)}, 6 * frame.entrance, frame.palette.object);
  }
};

inline constexpr KnockedScreen kKnockedScreen;
