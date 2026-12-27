#pragma once

#include <Geometry.h>
#include <unity.h>

#include <string>

/** The note says which case failed. */
inline void assertArea(const PixelArea& expected, const PixelArea& actual, const std::string& note = "") {
  TEST_ASSERT_EQUAL_MESSAGE(expected.x, actual.x, ("left " + note).c_str());
  TEST_ASSERT_EQUAL_MESSAGE(expected.y, actual.y, ("top " + note).c_str());
  TEST_ASSERT_EQUAL_MESSAGE(expected.width, actual.width, ("width " + note).c_str());
  TEST_ASSERT_EQUAL_MESSAGE(expected.height, actual.height, ("height " + note).c_str());
}
