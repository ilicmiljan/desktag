#include <Pose.h>
#include <unity.h>

TEST_CASE("eyes never open or close too far when a blend overshoots", "[Pose]") {
  const Pose awake{.eyeOpen = 1};
  const Pose asleep{.eyeOpen = 0};
  TEST_ASSERT_EQUAL_FLOAT(1, asleep.blendedWith(awake, 1.1f).eyeOpen);
  TEST_ASSERT_EQUAL_FLOAT(0, awake.blendedWith(asleep, 1.1f).eyeOpen);
}
