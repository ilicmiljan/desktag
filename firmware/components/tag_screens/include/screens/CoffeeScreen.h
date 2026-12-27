#pragma once

#include <Character.h>
#include <Motion.h>
#include <Props.h>

#include <cmath>

#include "GroupColors.h"
#include "Screen.h"

/** Looks at you over a steaming mug. */
class CoffeeScreen final : public Screen {
 public:
  constexpr CoffeeScreen()
      : Screen({
            .id = "coffee",
            .headline = "Coffee?",
            .detail = "I need a break",
            .colors = GroupColors::kYes,
        }) {}

  Pose pose(float time, const Stage&) const override {
    return {
        .headX = -12,
        .headTilt = 0.04f + std::sin(time * 1.4f) * 0.03f,
        .gazeX = glance(time, 1.6f, {10, 10, 0}),
        .gazeY = glance(time, 1.6f, {8, 8, 0}),
        .mouthWidth = 16,
        .upperLip = 7,
        .lowerLip = 7,
    };
  }

  void draw(const SceneFrame& frame) const override {
    const Character character(frame);
    character.draw();
    character.drawRestingPaw(-Character::kPawDistance);
    frame.painter.drawAt({.x = 66, .y = kDeskY, .scale = frame.entrance}, [&] { drawMug(frame); });
    character.drawPaw({40, kDeskY - 9}, 0.2f);
  }

 private:
  static void drawMug(const SceneFrame& frame) {
    Painter& painter = frame.painter;
    const Color color = frame.palette.object;
    Path handle;
    handle.arc({19, -18}, 9, 9, -1.6f, 1.6f);
    painter.stroke(handle, 6, color);
    painter.fillBox({-20, -35, 40, 35}, 9, color);
    painter.drawAt({.y = -17}, [&] { Props::drawHeart(painter, 8, frame.palette.accent); });
    for (const int wisp : {0, 1}) drawSteam(painter, wisp, frame.time, color);
  }

  static void drawSteam(Painter& painter, int wisp, float time, Color color) {
    constexpr int kSegments = 10;
    Path steam;
    for (int step = 0; step <= kSegments; ++step) {
      const float rise = static_cast<float>(step) / kSegments;
      steam.lineTo({-6 + wisp * 12 + std::sin(rise * 5 + time * 3 + wisp) * 3, -40 - rise * 17});
    }
    painter.stroke(steam, 4, color);
  }
};

inline constexpr CoffeeScreen kCoffeeScreen;
