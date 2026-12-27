#include <Painter.h>
#include <unity.h>

#include <algorithm>
#include <functional>

#include "PixelAreaAssertion.h"

namespace {

constexpr Color kWhite{255, 255, 255};

Bitmap drawIn(const PixelArea& area, const std::function<void(Painter&)>& drawing) {
  Bitmap bitmap(200, 100);
  Painter painter(bitmap);
  painter.begin(area);
  drawing(painter);
  painter.end();
  return bitmap;
}

Bitmap draw(const std::function<void(Painter&)>& drawing) { return drawIn({0, 0, 200, 100}, drawing); }

Bitmap drawText(std::string_view text, Point position, const TextStyle& style) {
  return draw([&](Painter& painter) { painter.drawText(text, position, style, kWhite); });
}

/** The smallest area around every pixel that was drawn. */
PixelArea drawnArea(const Bitmap& bitmap) {
  int left = bitmap.width(), top = bitmap.height(), right = 0, bottom = 0;
  for (int y = 0; y < bitmap.height(); ++y) {
    for (int x = 0; x < bitmap.width(); ++x) {
      if (bitmap.pixels()[y * bitmap.width() + x] == 0) continue;
      left = std::min(left, x);
      top = std::min(top, y);
      right = std::max(right, x + 1);
      bottom = std::max(bottom, y + 1);
    }
  }
  return right == 0 ? PixelArea{} : PixelArea{left, top, right - left, bottom - top};
}

float measure(std::string_view text, FontWeight weight = FontWeight::Medium) {
  Bitmap bitmap(1, 1);
  return Painter(bitmap).relativeTextWidth(text, weight);
}

}  // namespace

TEST_CASE("colors are stored as alpha, red, green and blue", "[Painter]") {
  const Bitmap bitmap = draw([](Painter& painter) { painter.fillBox({0, 0, 10, 10}, 0, {0x11, 0x22, 0x33}); });
  TEST_ASSERT_EQUAL_HEX32(0xFF112233, bitmap.pixels()[0]);
}

TEST_CASE("drawing changes only the pixels in its area", "[Painter]") {
  const Bitmap bitmap = drawIn({5, 6, 7, 8}, [](Painter& painter) { painter.fillBox({0, 0, 200, 100}, 0, kWhite); });
  assertArea({5, 6, 7, 8}, drawnArea(bitmap));
}

TEST_CASE("drawing starts without the shapes of the last one", "[Painter]") {
  const Bitmap bitmap = drawIn({0, 0, 20, 10}, [](Painter& painter) {
    painter.fillBox({0, 0, 200, 100}, 0, kWhite);
    painter.end();
    painter.begin({0, 50, 20, 10});
  });
  assertArea({0, 0, 20, 10}, drawnArea(bitmap));
}

TEST_CASE("placement moves and scales, also inside another one", "[Painter]") {
  const Bitmap bitmap = draw([](Painter& painter) {
    painter.drawAt({.x = 10, .y = 20, .scale = 2}, [&] {
      painter.drawAt({.x = 5, .y = 10, .scale = 3}, [&] { painter.fillBox({0, 0, 4, 2}, 0, kWhite); });
    });
  });
  assertArea({20, 40, 24, 12}, drawnArea(bitmap));
}

TEST_CASE("placement ends with its drawing", "[Painter]") {
  const Bitmap bitmap = draw([](Painter& painter) {
    painter.drawAt({.x = 50, .y = 50, .scale = 2, .angle = 1}, [] {});
    painter.fillBox({3, 4, 5, 6}, 0, kWhite);
  });
  assertArea({3, 4, 5, 6}, drawnArea(bitmap));
}

TEST_CASE("placement turns clockwise", "[Painter]") {
  const Bitmap bitmap = draw([](Painter& painter) {
    painter.drawAt({.x = 50, .y = 50, .angle = kPi / 2}, [&] { painter.fillBox({0, 0, 20, 4}, 0, kWhite); });
  });
  assertArea({46, 50, 4, 20}, drawnArea(bitmap));
}

TEST_CASE("stretching makes taller and thinner, and the pivot stays in place", "[Painter]") {
  const Bitmap bitmap = draw([](Painter& painter) {
    // The pivot is the bottom of the box.
    painter.drawAt({.x = 50, .y = 60, .stretch = 1.5f, .pivotY = 10},
                   [&] { painter.fillBox({-10, -10, 20, 20}, 0, kWhite); });
  });
  assertArea({45, 30, 10, 30}, drawnArea(bitmap));
}

TEST_CASE("text stands on its baseline", "[Painter]") {
  const PixelArea letter = drawnArea(drawText("H", {50, 60}, {.size = 40}));
  TEST_ASSERT_INT_WITHIN(1, 60, letter.bottom());
}

TEST_CASE("text starts at its position or is centered on it", "[Painter]") {
  const PixelArea left = drawnArea(drawText("H", {100, 60}, {.size = 40, .align = TextAlign::Left}));
  const PixelArea centered = drawnArea(drawText("H", {100, 60}, {.size = 40, .align = TextAlign::Center}));
  TEST_ASSERT_INT_WITHIN(4, 100, left.x);
  TEST_ASSERT_INT_WITHIN(2, 100, centered.x + centered.width / 2);
}

TEST_CASE("text is as wide as it was measured", "[Painter]") {
  for (const FontWeight weight : {FontWeight::Medium, FontWeight::Bold}) {
    const char* text = "Zurück um 13:30";
    const PixelArea drawn = drawnArea(drawText(text, {10, 60}, {.weight = weight, .size = 20}));
    // The space beside the first and last letter is measured, but not drawn.
    TEST_ASSERT_FLOAT_WITHIN(3, measure(text, weight) * 20, drawn.width);
  }
}

TEST_CASE("broken UTF-8 is left out", "[Painter]") {
  // A "ü" from a program that does not send UTF-8, and one that was cut in half.
  TEST_ASSERT_EQUAL_FLOAT(measure("Fr Sam"), measure("F\xFCr Sam"));
  TEST_ASSERT_EQUAL_FLOAT(measure("F"), measure("F\xC3"));
  assertArea(drawnArea(drawText("F", {10, 60}, {.size = 40})), drawnArea(drawText("F\xC3", {10, 60}, {.size = 40})));
}
