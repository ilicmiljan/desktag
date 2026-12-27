#pragma once

#include <Character.h>
#include <Motion.h>

#include <cmath>

#include "GroupColors.h"
#include "Screen.h"

/** Bounces happily and waves. */
class FreeScreen final : public Screen {
 public:
  constexpr FreeScreen()
      : Screen({
            .id = "free",
            .headline = "Free",
            .detail = "Come say hi",
            .colors = GroupColors::kYes,
        }) {}

  Pose pose(float time, const Stage&) const override {
    return {
        .headY = -std::abs(std::sin(time * 2.6f)) * 3,
        .headTilt = std::sin(time * 2.6f) * 0.03f,
        .gazeX = glance(time, 1.9f, {0, 0, 7, 0, -7}),
        .mouthY = 22,
        .mouthWidth = 22,
        .upperLip = 1,
        .lowerLip = 15,
    };
  }

  void draw(const SceneFrame& frame) const override {
    const Character character(frame);
    character.draw();
    character.drawRestingPaw(-Character::kPawDistance);
    character.drawArm(62, {80 + std::sin(frame.time * 9) * 7, 14 + (1 - frame.entrance) * 40});
  }
};

inline constexpr FreeScreen kFreeScreen;
