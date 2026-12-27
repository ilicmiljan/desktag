#pragma once

#include <Character.h>

#include <cmath>

#include "GroupColors.h"
#include "Screen.h"

/** Looks up at a running timer. */
class FiveMinutesScreen final : public Screen {
 public:
  constexpr FiveMinutesScreen()
      : Screen({
            .id = "five",
            .headline = "5 minutes",
            .detail = "Then I’m free",
            .colors = GroupColors::kSoon,
        }) {}

  Pose pose(float time, const Stage&) const override {
    return {
        .headX = -10,
        .headTilt = 0.04f + std::sin(time * 1.5f) * 0.03f,
        .gazeX = 5,
        .gazeY = -4,
        .mouthWidth = 16,
    };
  }

  void draw(const SceneFrame& frame) const override {
    const Character character(frame);
    character.draw();
    character.drawRestingPaws();
    frame.painter.drawAt({.x = 70, .y = -46, .scale = frame.entrance},
                         [&] { drawTimer(frame.painter, frame.palette, frame.time); });
  }

 private:
  static void drawTimer(Painter& painter, const Palette& palette, float time) {
    constexpr float kTop = -kPi / 2;
    const float remaining = 2 * kPi * (1 - std::fmod(time * 0.12f, 1.0f));
    painter.fillCircle({0, 0}, 25, palette.object);
    Path slice;
    slice.moveTo({0, 0}).arc({0, 0}, 18.5f, 18.5f, kTop, kTop + remaining).close();
    painter.fill(slice, palette.accent);
    painter.fillCircle({0, 0}, 4, palette.objectInk);
    painter.stroke({{0, 0}, {std::sin(remaining) * 13, -std::cos(remaining) * 13}}, 4, palette.objectInk);
  }
};

inline constexpr FiveMinutesScreen kFiveMinutesScreen;
