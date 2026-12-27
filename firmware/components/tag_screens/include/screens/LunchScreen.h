#pragma once

#include <Character.h>

#include <cmath>

#include "GroupColors.h"
#include "Screen.h"

/** Chews happily behind a burger. */
class LunchScreen final : public Screen {
 public:
  constexpr LunchScreen()
      : Screen({
            .id = "lunch",
            .headline = "Lunch",
            .detail = "Back at {time}",
            .colors = GroupColors::kSoon,
        }) {}

  Pose pose(float time, const Stage&) const override {
    const float chew = std::abs(std::sin(time * 6.5f));
    return {
        .headX = -14,
        .headStretch = 1 - chew * 0.02f,
        .eyeOpen = 0,
        .eyeArc = 1,
        .mouthY = 22,
        .upperLip = 3,
        .lowerLip = 3 + chew * 7,
    };
  }

  void draw(const SceneFrame& frame) const override {
    const Character character(frame);
    character.draw();
    character.drawRestingPaw(-Character::kPawDistance);
    const float lift = std::abs(std::sin(frame.time * 3.2f)) * 2;
    frame.painter.drawAt({.x = 56, .y = kDeskY - 1 - lift * frame.entrance, .scale = frame.entrance},
                         [&] { drawBurger(frame.painter, frame.palette); });
    character.drawPaw({32, kDeskY - 12}, -0.5f);
  }

 private:
  static void drawBurger(Painter& painter, const Palette& palette) {
    painter.fill(Path::roundedBox({-29, -44, 58, 21}, 17, 4), palette.object);
    for (const Point seed : {Point{-12, -36}, Point{2, -39}, Point{14, -34}}) {
      painter.fillCircle(seed, 1.9f, palette.objectInk);
    }
    painter.fillBox({-31, -22, 62, 6}, 3, palette.accent);
    painter.fillBox({-28, -15, 56, 7}, 3, palette.objectInk);
    painter.fillBox({-28, -7, 56, 8}, 4, palette.object);
  }
};

inline constexpr LunchScreen kLunchScreen;
