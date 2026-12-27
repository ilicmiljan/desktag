#pragma once

#include <Character.h>
#include <Props.h>

#include <cmath>

#include "GroupColors.h"
#include "Screen.h"

/** Nods to music with half-closed eyes. */
class FocusScreen final : public Screen {
 public:
  constexpr FocusScreen()
      : Screen({
            .id = "focus",
            .headline = "Focus",
            .detail = "Until {time}",
            .colors = GroupColors::kNo,
        }) {}

  Pose pose(float time, const Stage&) const override {
    return {
        .headY = std::abs(std::sin(time * 3.2f)) * 3,
        .headTilt = std::sin(time * 1.6f) * 0.03f,
        .lidDrop = 0.5f,
        .gazeY = 4,
        .mouthWidth = 13,
        .upperLip = 4,
        .lowerLip = 4,
        .blush = 0.8f,
    };
  }

  void draw(const SceneFrame& frame) const override {
    const Character character(frame);
    character.draw([&] { drawHeadphones(frame.painter, frame.palette); });
    character.drawRestingPaws(40);
  }

 private:
  static void drawHeadphones(Painter& painter, const Palette& palette) {
    Props::drawHeadband(painter, 76, 74, 11, palette.object);
    for (const float side : kSides) {
      painter.fillBox({side * 76 - 13, -20, 26, 46}, 12, palette.object);
      painter.fillBox({side * 76 - 5, -10, 10, 26}, 5, palette.accent);
    }
  }
};

inline constexpr FocusScreen kFocusScreen;
