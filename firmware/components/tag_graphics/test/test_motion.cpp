#include <Motion.h>
#include <unity.h>

namespace {

/** Looks at 0, 10 and -10 for one second each. */
float gaze(float time) { return glance(time, 1, {0, 10, -10}); }

}  // namespace

TEST_CASE("glance holds each value and starts over", "[Motion]") {
  TEST_ASSERT_EQUAL_FLOAT(0, gaze(0.5f));
  TEST_ASSERT_EQUAL_FLOAT(10, gaze(1.5f));
  TEST_ASSERT_EQUAL_FLOAT(-10, gaze(2.5f));
  TEST_ASSERT_EQUAL_FLOAT(0, gaze(3.5f));
}

TEST_CASE("glance moves to the next value without a jump", "[Motion]") {
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 0, gaze(1));
  TEST_ASSERT_GREATER_THAN_FLOAT(0, gaze(1.05f));
  TEST_ASSERT_LESS_THAN_FLOAT(10, gaze(1.05f));
}
