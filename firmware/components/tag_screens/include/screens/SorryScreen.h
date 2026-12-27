#pragma once

#include <Character.h>

#include <cmath>

#include "GroupColors.h"
#include "Screen.h"

/** Nods with big eyes and paws pressed together. */
class SorryScreen final : public Screen {
 public:
  constexpr SorryScreen()
      : Screen({
            .id = "sorry",
            .headline = "Not now",
            .detail = "Sorry, I’ll find you",
            .colors = GroupColors::kNo,
        }) {}

  Pose pose(float time, const Stage&) const override {
    return {
        .headY = 3 + nod(time),
        .headTilt = std::sin(time * 1.4f) * 0.05f,
        .eyeOffset = 31,
        .eyeWidth = 31,
        .eyeHeight = 37,
        .gazeY = -3,
        .mouthY = 27,
        .mouthWidth = 12,
        .upperLip = -4,
        .lowerLip = -4,
        .browWeight = 1,
        .browY = -30,
        .browTilt = -0.34f,
    };
  }

  void draw(const SceneFrame& frame) const override {
    Character(frame).draw();
    const Rect paw{-7.5f, -27 + nod(frame.time) * 1.5f, 15, 40};
    for (const float side : kSides) {
      frame.painter.drawAt({.x = side * 8.5f, .y = kDeskY + 4, .angle = side * -0.09f},
                           [&] { frame.painter.fillBox(paw, 7.5f, frame.palette.paw); });
    }
  }

 private:
  static float nod(float time) { return std::sin(time * 2.8f); }
};

inline constexpr SorryScreen kSorryScreen;
