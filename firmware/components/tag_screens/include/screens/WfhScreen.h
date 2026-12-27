#pragma once

#include <Character.h>

#include <cmath>

#include "GroupColors.h"
#include "Screen.h"

/** Smiles from inside a small house. */
class WfhScreen final : public Screen {
 public:
  constexpr WfhScreen()
      : Screen({
            .id = "wfh",
            .headline = "WFH",
            .detail = "Online, message me",
            .colors = GroupColors::kAway,
        }) {}

  Pose pose(float time, const Stage&) const override {
    return {
        .headY = 15,
        .headTilt = std::sin(time * 1.5f) * 0.04f,
        .eyeOpen = 0,
        .eyeArc = 1,
        .mouthY = 22,
        .upperLip = 7,
        .lowerLip = 7,
    };
  }

  void draw(const SceneFrame& frame) const override {
    const Character character(frame);
    character.draw();
    character.drawRestingPaws(40);
    drawHouse(frame.painter, frame.palette, frame.entrance);
  }

 private:
  static void drawHouse(Painter& painter, const Palette& palette, float entrance) {
    constexpr float kWallX = 84;
    constexpr float kEavesY = -34;
    painter.fillBox({42, -94 + (1 - entrance) * 20, 17, 34}, 4, palette.accent);
    for (const float side : kSides) {
      painter.stroke({{side * kWallX, kDeskY}, {side * kWallX, kEavesY}}, 9, palette.object);
    }
    const Path roof{{-kWallX - 9, kEavesY}, {0, std::lerp(kEavesY, -90.0f, entrance)}, {kWallX + 9, kEavesY}};
    painter.stroke(roof, 12, palette.object);
  }
};

inline constexpr WfhScreen kWfhScreen;
