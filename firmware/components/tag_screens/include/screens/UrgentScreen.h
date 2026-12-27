#pragma once

#include <Character.h>
#include <Motion.h>
#include <Props.h>

#include <cmath>

#include "Screen.h"

/** Holds an arrow sign that points to someone else. */
class UrgentScreen final : public Screen {
 public:
  constexpr UrgentScreen()
      : Screen({
            .id = "urgent",
            .headline = "Urgent?",
            .detail = "Ask {name} instead",
        }) {}

  Pose pose(float time, const Stage&) const override {
    return {
        .headX = -24,
        .gazeX = glance(time, 1.2f, {10, 10, 0}),
        .mouthY = 26,
        .mouthWidth = 9,
        .upperLip = -4,
        .lowerLip = 5,
        .blush = 0.5f,
    };
  }

  void draw(const SceneFrame& frame) const override {
    const Character character(frame);
    character.draw();
    character.drawRestingPaw(-Character::kPawDistance);
    frame.painter.drawAt({.x = 68, .y = kDeskY, .scale = 0.86f * frame.entrance},
                         [&] { drawSign(frame.painter, frame.palette, frame.time); });
    character.drawPaw({54, kDeskY - 8}, -0.3f);
  }

 private:
  static void drawSign(Painter& painter, const Palette& palette, float time) {
    painter.stroke({{0, 0}, {0, -52}}, 7, palette.objectShade);
    painter.drawAt({.x = std::abs(std::sin(time * 3)) * 4, .y = -64}, [&] {
      Path arrow{{-27, -16}, {9, -16}, {26, 0}, {9, 16}, {-27, 16}};
      arrow.close();
      painter.fill(arrow, palette.object);
      painter.stroke(arrow, 8, palette.object);
      Props::drawSymbol(painter, "!", 32, palette.objectInk);
    });
  }
};

inline constexpr UrgentScreen kUrgentScreen;
