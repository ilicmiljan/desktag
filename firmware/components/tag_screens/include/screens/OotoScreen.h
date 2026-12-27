#pragma once

#include <Character.h>

#include <cmath>

#include "GroupColors.h"
#include "Screen.h"

/** Relaxes in the sun, and sometimes looks over the sunglasses. */
class OotoScreen final : public Screen {
 public:
  constexpr OotoScreen()
      : Screen({
            .id = "ooto",
            .headline = "OOTO",
            .detail = "Back {date}",
            .colors = GroupColors::kAway,
        }) {}

  Pose pose(float time, const Stage&) const override {
    return {
        .headTilt = std::sin(time * 1.3f) * 0.05f,
        .eyeY = -4,
        .mouthY = 23,
        .mouthWidth = 28,
        .upperLip = 3,
        .lowerLip = 15,
    };
  }

  void draw(const SceneFrame& frame) const override {
    frame.painter.drawAt({.x = -70, .y = -58, .scale = frame.entrance}, [&] { drawSun(frame); });
    const Character character(frame);
    character.draw([&] { drawSunglasses(frame); });
    character.drawRestingPaws();
  }

 private:
  static void drawSun(const SceneFrame& frame) {
    constexpr int kRays = 8;
    for (int ray = 0; ray < kRays; ++ray) {
      const float angle = frame.time * 0.6f + ray * 2 * kPi / kRays;
      const Point direction{std::cos(angle), std::sin(angle)};
      frame.painter.stroke({{direction.x * 20, direction.y * 20}, {direction.x * 26, direction.y * 26}}, 5,
                           frame.palette.accent);
    }
    frame.painter.fillCircle({0, 0}, 13.5f, frame.palette.accent);
  }

  /** How far the glasses have slid down. They do so for a moment every six seconds. */
  static float slip(float time) {
    constexpr float kInterval = 6, kStart = 4, kDuration = 1.4f;
    const float elapsed = std::fmod(time, kInterval) - kStart;
    return elapsed > 0 && elapsed < kDuration ? std::sin(elapsed / kDuration * kPi) * 20 : 0;
  }

  static void drawSunglasses(const SceneFrame& frame) {
    Painter& painter = frame.painter;
    const Palette& palette = frame.palette;
    const Color lensColor = palette.head ? palette.eye : palette.object;
    const Color glareColor = palette.head ? palette.eyeHighlight : palette.objectInk;
    const float y = frame.pose.eyeY - 1 + slip(frame.time) - (1 - frame.entrance) * 60;

    painter.stroke({{-68, y - 8}, {68, y - 8}}, 6, lensColor);
    for (const float side : kSides) {
      const float x = side * 29;
      painter.fill(Path::roundedBox({x - 24, y - 17, 48, 35}, 8, 17), lensColor);
      painter.stroke({{x - 11, y + 5}, {x - 1, y - 8}}, 5, glareColor);
    }
  }
};

inline constexpr OotoScreen kOotoScreen;
