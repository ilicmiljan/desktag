#pragma once

#include <Character.h>
#include <Motion.h>

#include <cmath>

#include "GroupColors.h"
#include "Screen.h"

/** Sits between two colleagues who take turns speaking. */
class MeetingScreen final : public Screen {
 public:
  constexpr MeetingScreen()
      : Screen({
            .id = "meeting",
            .headline = "Meeting",
            .detail = "Until {time}",
            .colors = GroupColors::kSoon,
        }) {}

  Pose pose(float time, const Stage&) const override {
    const bool isSpeaking = speaker(time) == Speaker::Character;
    return {
        .headY = 6,
        .eyeOffset = 22,
        .eyeWidth = 20,
        .eyeHeight = 28,
        // Looks at whoever is speaking.
        .gazeX = glance(time, kTurnSeconds, {-9, 9, 0, 9}),
        .mouthY = 23,
        .mouthWidth = 12,
        .upperLip = 4,
        .lowerLip = 4 + (isSpeaking ? std::abs(std::sin(time * 9)) * 7 : 0),
        .blush = 0.6f,
    };
  }

  void draw(const SceneFrame& frame) const override {
    drawColleague(frame, -1, speaker(frame.time) == Speaker::LeftColleague);
    drawColleague(frame, 1, speaker(frame.time) == Speaker::RightColleague);
    frame.painter.drawAt({.y = kDeskY, .scale = 0.68f, .pivotY = kDeskY}, [&] { Character(frame).draw(); });
  }

 private:
  enum class Speaker { LeftColleague, RightColleague, Character };

  static constexpr float kTurnSeconds = 1.7f;

  static Speaker speaker(float time) {
    constexpr Speaker kTurns[] = {Speaker::LeftColleague, Speaker::RightColleague, Speaker::Character,
                                  Speaker::RightColleague};
    return kTurns[static_cast<size_t>(time / kTurnSeconds) % std::size(kTurns)];
  }

  static void drawColleague(const SceneFrame& frame, float side, bool isSpeaking) {
    Painter& painter = frame.painter;
    const Palette& palette = frame.palette;
    const float gaze = side * -8;
    const float bounce = isSpeaking ? std::abs(std::sin(frame.time * 9)) * 3 : 0;
    const Color featureColor = palette.head ? palette.eye : palette.colleague;
    const Placement seat{.x = side * 69, .y = kDeskY, .scale = 0.56f * frame.entrance, .pivotY = kDeskY + bounce};
    painter.drawAt(seat, [&] {
      if (palette.head) Character::drawHead(painter, palette.colleague);
      for (const float eyeSide : kSides) painter.fillBox({eyeSide * 19 - 8 + gaze, -28, 16, 23}, 8, featureColor);
      painter.stroke({{gaze - 6, 12}, {gaze, isSpeaking ? 17.0f : 14.0f}, {gaze + 6, 12}}, 5, featureColor);
    });
  }
};

inline constexpr MeetingScreen kMeetingScreen;
