#pragma once

#include <Character.h>
#include <Props.h>

#include <algorithm>
#include <cmath>

#include "GroupColors.h"
#include "Screen.h"

/** Types behind a laptop, eyes on the screen. */
class BusyScreen final : public Screen {
 public:
  constexpr BusyScreen()
      : Screen({
            .id = "busy",
            .headline = "Busy",
            .detail = "Free at {time}",
            .colors = GroupColors::kNo,
        }) {}

  Pose pose(float time, const Stage&) const override {
    return {
        .headY = 2 + std::abs(std::sin(time * 9)) * 0.8f,
        .eyeY = -20,
        .eyeHeight = 32,
        .lidDrop = 0.27f,
        .lidTilt = 0.13f,
        // Reads line by line.
        .gazeX = std::fmod(time * 0.7f, 1.0f) * 14 - 7,
        .gazeY = 3,
        .mouthY = 10,
        .mouthWidth = 10,
        .upperLip = 0,
        .lowerLip = 0,
        .blush = 0,
    };
  }

  void draw(const SceneFrame& frame) const override {
    const Character character(frame);
    character.draw();
    frame.painter.drawAt({.y = kDeskY, .scale = frame.entrance}, [&] { drawLaptop(frame); });
    // The paws type in turn.
    for (const float side : kSides) {
      const float lift = std::max(0.0f, -side * std::sin(frame.time * 18)) * 5;
      character.drawPaw({side * 60, kDeskY - 7 - lift});
    }
  }

 private:
  static void drawLaptop(const SceneFrame& frame) {
    const float heartSize = 9 + std::abs(std::sin(frame.time * 2.2f)) * 1.5f;
    frame.painter.fillBox({-56, -54, 112, 56}, 10, frame.palette.object);
    frame.painter.drawAt({.y = -27}, [&] { Props::drawHeart(frame.painter, heartSize, frame.palette.accent); });
  }
};

inline constexpr BusyScreen kBusyScreen;
