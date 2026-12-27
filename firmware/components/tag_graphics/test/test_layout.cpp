#include <Layout.h>
#include <unity.h>

#include <cmath>
#include <string>

#include "PixelAreaAssertion.h"

namespace {

/** For the message of a failed check. */
std::string sizeOf(const Panel& panel) { return std::to_string(panel.width) + " x " + std::to_string(panel.height); }

Layout build(const Panel& panel, std::string_view headline, std::string_view detail) {
  Bitmap bitmap(1, 1);
  const Painter painter(bitmap);
  return LayoutBuilder(panel, painter).build(headline, detail);
}

float widthOf(const std::string& line, const TextBlock& block) {
  Bitmap bitmap(1, 1);
  return Painter(bitmap).relativeTextWidth(line, block.weight) * block.fontSize;
}

bool isOnPanel(Point point, const Panel& panel) {
  if (panel.isRound) {
    const float radius = panel.width / 2.0f;
    return std::hypot(point.x - radius, point.y - radius) <= radius;
  }
  return point.x >= 0 && point.x <= panel.width && point.y >= 0 && point.y <= panel.height;
}

/** Checks the lower corners of each line, because a round panel gets narrower towards the bottom. */
bool fits(const TextBlock& block, const Layout& layout, const Panel& panel) {
  float baseline = block.firstBaseline;
  for (const std::string& line : block.lines) {
    const float width = widthOf(line, block);
    const float left = layout.textAlign == TextAlign::Center ? layout.textX - width / 2 : layout.textX;
    if (!isOnPanel({left, baseline}, panel) || !isOnPanel({left + width, baseline}, panel)) return false;
    baseline += block.lineHeight;
  }
  return true;
}

}  // namespace

TEST_CASE("character has all the space that artwork may use", "[Layout]") {
  for (const Panel& panel : Panels::kAll) {
    const std::string size = sizeOf(panel);
    const Layout layout = build(panel, "Lunch", "Back at 1");
    // Pose.h promises x = -100 to 100, and y = -100 to the desk edge, which is placed at (x, y).
    const auto& character = layout.character;
    TEST_ASSERT_GREATER_OR_EQUAL_FLOAT_MESSAGE(0, character.x - 100 * character.scale, size.c_str());
    TEST_ASSERT_LESS_OR_EQUAL_FLOAT_MESSAGE(layout.sceneArea.right(), character.x + 100 * character.scale,
                                            size.c_str());
    TEST_ASSERT_GREATER_OR_EQUAL_FLOAT_MESSAGE(0, character.y - (100 + kDeskY) * character.scale, size.c_str());
  }
}

TEST_CASE("scene ends exactly at the desk edge", "[Layout]") {
  for (const Panel& panel : Panels::kAll) {
    const std::string size = sizeOf(panel);
    const Layout layout = build(panel, "Lunch", "Back at 1");
    TEST_ASSERT_EQUAL_FLOAT_MESSAGE(layout.desk.y, layout.sceneArea.bottom(), size.c_str());
    TEST_ASSERT_EQUAL_FLOAT_MESSAGE(layout.desk.y, layout.character.y, size.c_str());
  }
}

TEST_CASE("character and desk stay in place when the text changes", "[Layout]") {
  for (const Panel& panel : Panels::kAll) {
    const std::string size = sizeOf(panel);
    const Layout shortText = build(panel, "Free", "");
    const Layout longText = build(panel, "Do not disturb", "In a call until four, please send me a message");
    assertArea(shortText.sceneArea, longText.sceneArea, size);
    TEST_ASSERT_EQUAL_FLOAT_MESSAGE(shortText.character.x, longText.character.x, size.c_str());
    TEST_ASSERT_EQUAL_FLOAT_MESSAGE(shortText.character.scale, longText.character.scale, size.c_str());
    TEST_ASSERT_EQUAL_FLOAT_MESSAGE(shortText.desk.y, longText.desk.y, size.c_str());
  }
}

TEST_CASE("text is beside or below the scene, which is redrawn in every frame", "[Layout]") {
  constexpr float kLetterHeight = 0.75f;
  for (const Panel& panel : Panels::kAll) {
    const std::string size = sizeOf(panel);
    const Layout layout = build(panel, "Do not disturb", "In a call until four, please send me a message");
    const float top = layout.headline.firstBaseline - layout.headline.fontSize * kLetterHeight;
    const bool isBeside = layout.textX >= layout.sceneArea.right();
    const bool isBelow = top >= layout.desk.y + layout.desk.height;
    TEST_ASSERT_TRUE_MESSAGE(isBeside || isBelow, size.c_str());
  }
}

TEST_CASE("long texts still fit", "[Layout]") {
  constexpr const char* kHeadlines[] = {"Do not disturb", "Donaudampfschifffahrt"};
  constexpr const char* kDetails[] = {"In a call until four, please send me a message or ask Alexandra next door",
                                      "https://example.com/calendar/2026-12-27"};
  for (const Panel& panel : Panels::kAll) {
    const std::string size = sizeOf(panel);
    for (const char* headline : kHeadlines) {
      for (const char* detail : kDetails) {
        const Layout layout = build(panel, headline, detail);
        TEST_ASSERT_TRUE_MESSAGE(fits(layout.headline, layout, panel), size.c_str());
        TEST_ASSERT_TRUE_MESSAGE(fits(layout.detail, layout, panel), size.c_str());
      }
    }
  }
}

TEST_CASE("only long text is split in two, between words", "[Layout]") {
  for (const Panel& panel : Panels::kAll) {
    const std::string size = sizeOf(panel);
    const Layout shortText = build(panel, "Free", "Back at 3");
    TEST_ASSERT_EQUAL_MESSAGE(1, shortText.detail.lines.size(), size.c_str());

    const Layout longText = build(panel, "Free", "Sorry, I will find you later today");
    TEST_ASSERT_EQUAL_MESSAGE(2, longText.detail.lines.size(), size.c_str());
    TEST_ASSERT_EQUAL_STRING_MESSAGE("Sorry, I will find you later today",
                                     (longText.detail.lines[0] + " " + longText.detail.lines[1]).c_str(), size.c_str());
  }
}

TEST_CASE("headline and detail can be left out", "[Layout]") {
  for (const Panel& panel : Panels::kAll) {
    const std::string size = sizeOf(panel);
    TEST_ASSERT_EQUAL_MESSAGE(0, build(panel, "", "Back at 1").headline.lines.size(), size.c_str());
    TEST_ASSERT_EQUAL_MESSAGE(0, build(panel, "Lunch", "").detail.lines.size(), size.c_str());
  }
}

TEST_CASE("character leaves on the side without text", "[Layout]") {
  constexpr float kLeft = -1;
  constexpr float kRight = 1;
  TEST_ASSERT_EQUAL_FLOAT(kRight, build(Panels::kWaffle, "BRB", "").stage.exitSide);
  TEST_ASSERT_EQUAL_FLOAT(kLeft, build(Panels::kWaffle.turnedSideways(), "BRB", "").stage.exitSide);
  TEST_ASSERT_EQUAL_FLOAT(kRight, build(Panels::kPancake, "BRB", "").stage.exitSide);
}
