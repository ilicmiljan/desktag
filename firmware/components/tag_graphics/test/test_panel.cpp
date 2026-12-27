#include <Panel.h>
#include <unity.h>

TEST_CASE("panel is measured by its diagonal, or its diameter when round", "[Panel]") {
  constexpr Panel rectangle{.width = 300, .height = 400, .diagonalInches = 2, .cornerRadius = 0, .isRound = false};
  constexpr Panel round{.width = 500, .height = 500, .diagonalInches = 2, .cornerRadius = 250, .isRound = true};
  // Both have 500 pixels on 2 inches, which is 50.8 mm.
  TEST_ASSERT_EQUAL_FLOAT(500 / 50.8f, rectangle.pixelsPerMm());
  TEST_ASSERT_EQUAL_FLOAT(500 / 50.8f, round.pixelsPerMm());
}
