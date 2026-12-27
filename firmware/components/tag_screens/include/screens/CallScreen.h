#pragma once

#include <Character.h>
#include <Motion.h>
#include <Props.h>

#include <cmath>

#include "GroupColors.h"
#include "Screen.h"

/** Talks into a headset, with a moving voice bubble. */
class CallScreen final : public Screen {
 public:
  constexpr CallScreen()
      : Screen({
            .id = "call",
            .headline = "On a call",
            .detail = "Mic is live",
            .colors = GroupColors::kNo,
        }) {}

  Pose pose(float time, const Stage&) const override {
    return {
        .headTilt = std::sin(time * 1.9f) * 0.04f,
        .gazeX = glance(time, 2.1f, {6, -6, 0}),
        .gazeY = -2,
        .mouthWidth = 14,
        .upperLip = 0,
        .lowerLip = 2 + std::abs(std::sin(time * 8) * std::sin(time * 3.1f)) * 13,
        .blush = 0.5f,
    };
  }

  void draw(const SceneFrame& frame) const override {
    const Character character(frame);
    character.draw([&] { drawHeadset(frame.painter, frame.palette); });
    character.drawRestingPaw(Character::kPawDistance);
    frame.painter.drawAt({.x = 78, .y = -58, .scale = frame.entrance}, [&] { drawVoiceBubble(frame); });
  }

 private:
  static void drawHeadset(Painter& painter, const Palette& palette) {
    Props::drawHeadband(painter, 75, 73, 7, palette.object);
    Path microphoneArm;
    microphoneArm.moveTo({-74, 16}).quadraticTo({-68, 48}, {-30, 42});
    painter.stroke(microphoneArm, 5, palette.object);
    painter.fillBox({-88, -16, 26, 38}, 12, palette.object);
    painter.fillBox({67, -12, 14, 26}, 7, palette.object);
    painter.fillBox({-36, 35, 18, 13}, 6.5f, palette.accent);
  }

  static void drawVoiceBubble(const SceneFrame& frame) {
    Props::drawSpeechBubble(frame.painter, 44, 32, frame.palette.object);
    for (const int bar : {0, 1, 2}) {
      const float height = 6 + std::abs(std::sin(frame.time * 7 + bar * 1.3f)) * 11;
      frame.painter.fillBox({-13.0f + bar * 10, -height / 2, 6, height}, 3, frame.palette.objectInk);
    }
  }
};

inline constexpr CallScreen kCallScreen;
