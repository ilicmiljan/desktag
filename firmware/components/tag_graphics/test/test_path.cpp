#include <Path.h>
#include <unity.h>

#include <cmath>

namespace {

/** A point on the curve that starts at curve[0], with `progress` from 0 to 1. */
Point pointOn(const Point* curve, float progress) {
  const float rest = 1 - progress;
  const float weights[] = {rest * rest * rest, 3 * rest * rest * progress, 3 * rest * progress * progress,
                           progress * progress * progress};
  Point point;
  for (int i = 0; i < 4; ++i) {
    point.x += weights[i] * curve[i].x;
    point.y += weights[i] * curve[i].y;
  }
  return point;
}

void assertPoint(Point expected, Point actual) {
  TEST_ASSERT_FLOAT_WITHIN_MESSAGE(0.01f, expected.x, actual.x, "x");
  TEST_ASSERT_FLOAT_WITHIN_MESSAGE(0.01f, expected.y, actual.y, "y");
}

}  // namespace

TEST_CASE("arc follows the circle clockwise from the right", "[Path]") {
  constexpr Point center{10, 20};
  constexpr float kRadius = 50;
  Path path;
  path.arc(center, kRadius, kRadius, 0, 1.5f * kPi);

  const auto points = path.points();
  assertPoint({60, 20}, points.front());
  assertPoint({10, -30}, points.back());
  for (size_t curve = 0; curve + 3 < points.size(); curve += 3) {
    for (const float progress : {0.25f, 0.5f, 0.75f}) {
      const Point point = pointOn(&points[curve], progress);
      TEST_ASSERT_FLOAT_WITHIN(0.05f, kRadius, std::hypot(point.x - center.x, point.y - center.y));
    }
  }
}

TEST_CASE("quadratic curve reaches halfway to its control point", "[Path]") {
  Path path;
  path.moveTo({0, 0}).quadraticTo({10, 20}, {20, 0});
  assertPoint({10, 10}, pointOn(path.points().data(), 0.5f));
  assertPoint({20, 0}, path.points().back());
}

TEST_CASE("rounded box has its own corners at the top and bottom", "[Path]") {
  const Path box = Path::roundedBox({0, 0, 100, 50}, 20, 5);
  // The outline starts on the left side, where the corner at the top left begins.
  assertPoint({0, 20}, box.points().front());
  // It ends there too, below the corner at the bottom left.
  assertPoint({0, 45}, box.points().back());
}
