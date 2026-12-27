#include <Color.h>
#include <unity.h>

TEST_CASE("blending goes from one color to the other", "[Color]") {
  constexpr Color from{200, 0, 100};
  constexpr Color to{100, 255, 100};
  constexpr Color middle{150, 128, 100};
  const Color start = from.blendedWith(to, 0);
  const Color halfway = from.blendedWith(to, 0.5f);
  const Color end = from.blendedWith(to, 1);
  TEST_ASSERT_EQUAL_UINT8_ARRAY(&from, &start, 3);
  TEST_ASSERT_EQUAL_UINT8_ARRAY(&middle, &halfway, 3);
  TEST_ASSERT_EQUAL_UINT8_ARRAY(&to, &end, 3);
}

TEST_CASE("hex color is red, green and blue", "[Color]") {
  constexpr Color expected{0x48, 0xE0, 0x70};
  constexpr Color actual = Color::fromHex(0x48E070);
  TEST_ASSERT_EQUAL_UINT8_ARRAY(&expected, &actual, 3);
}
