#pragma once

#include <Character.h>
#include <Motion.h>

#include <cmath>

#include "GroupColors.h"
#include "Screen.h"

/** Trembles and sweats between two stacks of paper. */
class DeadlineScreen final : public Screen {
 public:
  constexpr DeadlineScreen()
      : Screen({
            .id = "deadline",
            .headline = "Deadline",
            .detail = "Message me instead",
            .colors = GroupColors::kNo,
        }) {}

  Pose pose(float time, const Stage&) const override {
    return {
        .headX = std::sin(time * 31) * 0.9f,
        .eyeOffset = 27,
        .eyeY = 2,
        .eyeWidth = 21,
        .eyeHeight = 25,
        .gazeX = glance(time, 0.7f, {-7, 7, 0, 7, -7}),
        .mouthY = 27,
        .mouthWidth = 30,
        .upperLip = 0,
        .lowerLip = 0,
        .mouthWobble = 3 + std::sin(time * 9),
        .blush = 0,
        .browWeight = 1,
        .browY = -27,
        .browTilt = -0.36f,
    };
  }

  void draw(const SceneFrame& frame) const override {
    Character(frame).draw();
    drawPaperStack(frame, -73, 6, 0);
    drawPaperStack(frame, 73, 9, 2);
    drawSweatDrop(frame, -50, 0);
    drawSweatDrop(frame, 50, 0.5f);
  }

 private:
  /** `sway` makes the stacks lean and move differently. */
  static void drawPaperStack(const SceneFrame& frame, float x, int sheets, float sway) {
    frame.painter.drawAt({.x = x, .y = kDeskY, .scale = frame.entrance}, [&] {
      for (int sheet = 0; sheet < sheets; ++sheet) {
        const float offset = std::sin(sheet * 2.4f + sway) * 3 + std::sin(frame.time * 3 + sway) * sheet * 0.25f;
        const Color color = sheet % 3 == 1 ? frame.palette.objectShade : frame.palette.object;
        frame.painter.fillBox({-20 + offset, -8.0f - sheet * 9, 40, 7.5f}, 2.5f, color);
      }
    });
  }

  /** `delay` is a part of the fall, from 0 to 1. */
  static void drawSweatDrop(const SceneFrame& frame, float x, float delay) {
    const float progress = std::fmod(frame.time * 0.8f + delay, 1.0f);
    const float scale = frame.entrance * std::sin(progress * kPi);
    frame.painter.drawAt({.x = x, .y = -46 + progress * 26, .scale = scale}, [&] {
      Path drop;
      drop.moveTo({0, -11})
          .cubicTo({3, -4}, {7, 0}, {7, 4})
          .arc({0, 4}, 7, 7, 0, kPi)
          .cubicTo({-7, 0}, {-3, -4}, {0, -11});
      frame.painter.fill(drop, frame.palette.object);
    });
  }
};

inline constexpr DeadlineScreen kDeadlineScreen;
