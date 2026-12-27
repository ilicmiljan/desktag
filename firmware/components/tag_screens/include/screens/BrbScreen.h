#pragma once

#include <Character.h>
#include <Motion.h>

#include <cmath>

#include "GroupColors.h"
#include "Screen.h"

/** Hurries off the edge of the panel, away from the text. */
class BrbScreen final : public Screen {
 public:
  constexpr BrbScreen()
      : Screen({
            .id = "brb",
            .headline = "BRB",
            .detail = "Back at {time}",
            .colors = GroupColors::kSoon,
        }) {}

  Pose pose(float time, const Stage& stage) const override {
    return {
        .headX = stage.exitSide * (stage.halfWidth - 34 + std::sin(time * 3) * 2),
        .headY = -std::abs(std::sin(time * 6)) * 3,
        .headTilt = stage.exitSide * 0.1f,
        .gazeX = stage.exitSide * glance(time, 1.4f, {-9, -9, 6}),
        .mouthWidth = 14,
        .upperLip = 5,
        .lowerLip = 5,
        .blush = 0.7f,
    };
  }

  void draw(const SceneFrame& frame) const override {
    Character(frame).draw();
    for (const int row : {0, 1, 2}) drawSpeedLine(frame, row);
  }

 private:
  static void drawSpeedLine(const SceneFrame& frame, int row) {
    const bool isMiddle = row == 1;
    const float progress = std::fmod(frame.time * 1.6f + row * 0.33f, 1.0f);
    const float x = frame.stage.halfWidth - 122 - progress * 16 - (isMiddle ? 10 : 0);
    const float length = (isMiddle ? 44 : 30) * (1 - progress * 0.5f) * frame.entrance;
    const float y = -8 + row * 22;
    const float side = frame.stage.exitSide;
    const Color color = isMiddle ? frame.palette.object : frame.palette.objectShade;
    frame.painter.stroke({{side * x, y}, {side * (x - length), y}}, 6 * frame.entrance, color);
  }
};

inline constexpr BrbScreen kBrbScreen;
