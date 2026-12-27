#include "PixelAreaAssertion.h"

TEST_CASE("area grows until its edges are multiples of the step", "[Geometry]") {
  assertArea({4, 4, 12, 4}, PixelArea{5, 6, 10, 2}.alignedTo(4));
  assertArea({4, 8, 12, 4}, PixelArea{4, 8, 12, 4}.alignedTo(4));
}
