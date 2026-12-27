#pragma once

#include <Character.h>

#include <cmath>

#include "GroupColors.h"
#include "Screen.h"

/** Jumps with both arms up. */
class ComingScreen final : public Screen {
 public:
  constexpr ComingScreen()
      : Screen({
            .id = "coming",
            .headline = "Coming!",
            .detail = "One second",
            .colors = GroupColors::kYes,
        }) {}

  Pose pose(float time, const Stage&) const override {
    return {
        .headY = -std::abs(std::sin(time * 5)) * 7,
        .headTilt = std::sin(time * 5) * 0.05f,
        .eyeOpen = 0,
        .eyeArc = 1,
        .mouthY = 18,
        .mouthWidth = 26,
        .upperLip = 1,
        .lowerLip = 19,
    };
  }

  void draw(const SceneFrame& frame) const override {
    const Character character(frame);
    character.draw();
    for (const float side : kSides) {
      character.drawArm(side * 64, {side * (80 + std::sin(frame.time * 10) * 6), (1 - frame.entrance) * 40});
    }
  }
};

inline constexpr ComingScreen kComingScreen;
