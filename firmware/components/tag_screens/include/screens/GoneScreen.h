#pragma once

#include <Character.h>
#include <Props.h>

#include <cmath>

#include "GroupColors.h"
#include "Screen.h"

/** Sleeps in a nightcap. */
class GoneScreen final : public Screen {
 public:
  constexpr GoneScreen()
      : Screen({
            .id = "gone",
            .headline = "Gone home",
            .detail = "Back at {time}",
            .colors = GroupColors::kAway,
        }) {}

  Pose pose(float time, const Stage&) const override {
    return {
        .headY = 7,
        .headTilt = -0.06f,
        .headStretch = 1 + breath(time) * 0.03f,
        .eyeY = 2,
        .eyeOpen = 0,
        .eyeArc = -1,
        .mouthY = 22,
        .mouthWidth = 8,
        .upperLip = -3,
        .lowerLip = 3 + breath(time) * 2,
    };
  }

  void draw(const SceneFrame& frame) const override {
    const Character character(frame);
    character.draw([&] { drawNightcap(frame); });
    character.drawRestingPaws();
    for (const int index : {0, 1, 2}) drawSnore(frame, index);
  }

 private:
  /** Slow breathing, from -1 to 1. */
  static float breath(float time) { return std::sin(time * 1.3f); }

  static void drawNightcap(const SceneFrame& frame) {
    Painter& painter = frame.painter;
    const Color trimColor = frame.palette.object;
    Path cap;
    cap.moveTo({-50, -45})
        .quadraticTo({-30, -104}, {24, -90})
        .quadraticTo({66, -80}, {78, -44})
        .quadraticTo({60, -60}, {47, -47})
        .close();
    painter.fill(cap, frame.palette.accent);
    painter.fillCircle({79, -37 + breath(frame.time) * 2}, 11, trimColor);
    painter.drawAt({.angle = 0.01f}, [&] { painter.fillBox({-57, -56, 112, 18}, 9, trimColor); });
  }

  static void drawSnore(const SceneFrame& frame, int index) {
    const float progress = std::fmod(frame.time * 0.32f + index / 3.0f, 1.0f);
    const Placement placement{
        .x = -66 - progress * 18 + std::sin(progress * 6) * 4,
        .y = -30 - progress * 52,
        .scale = frame.entrance * std::sin(progress * kPi),
        .angle = -0.15f,
    };
    frame.painter.drawAt(placement,
                         [&] { Props::drawSymbol(frame.painter, "z", 20 + progress * 16, frame.palette.object); });
  }
};

inline constexpr GoneScreen kGoneScreen;
