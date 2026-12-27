#pragma once

#include <Character.h>
#include <Props.h>

#include <cmath>

#include "GroupColors.h"
#include "Screen.h"

/** Raises an eyebrow next to a question mark. */
class QuickScreen final : public Screen {
 public:
  constexpr QuickScreen()
      : Screen({
            .id = "quick",
            .headline = "Be quick",
            .detail = "2 minutes is fine",
            .colors = GroupColors::kSoon,
        }) {}

  Pose pose(float time, const Stage&) const override {
    return {
        .headX = -8,
        .headTilt = 0.05f + std::sin(time * 1.7f) * 0.03f,
        .leftEyeScale = 0.86f,
        .rightEyeScale = 1.08f,
        .gazeX = 5,
        .gazeY = -3,
        .mouthWidth = 15,
        .upperLip = 4,
        .lowerLip = 4,
        .blush = 0.7f,
        .browWeight = 1,
        .browY = -30,
    };
  }

  void draw(const SceneFrame& frame) const override {
    Painter& painter = frame.painter;
    const Character character(frame);
    character.draw();
    character.drawRestingPaws();
    const float y = -48 + std::sin(frame.time * 2.4f) * 2;
    painter.drawAt({.x = 72, .y = y, .scale = frame.entrance, .angle = 0.06f}, [&] {
      Props::drawSpeechBubble(painter, 42, 38, frame.palette.object);
      Props::drawSymbol(painter, "?", 32, frame.palette.objectInk);
    });
  }
};

inline constexpr QuickScreen kQuickScreen;
