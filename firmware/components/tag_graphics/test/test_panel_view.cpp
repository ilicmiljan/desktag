#include <PanelView.h>
#include <unity.h>

#include <algorithm>
#include <array>

TEST_CASE("picture is turned for the panel", "[PanelView]") {
  // Red, green and blue on the first row, white and black pixels on the second.
  Bitmap picture(3, 2);
  const uint32_t colors[] = {0xFFFF0000, 0xFF00FF00, 0xFF0000FF, 0xFFFFFFFF, 0xFF000000, 0xFF000000};
  std::ranges::copy(colors, picture.pixels());
  // RGB565 with the high byte first in memory.
  constexpr uint16_t R = 0x00F8, G = 0xE007, B = 0x1F00, W = 0xFFFF, K = 0x0000;

  const auto assertPanelShows = [&](const char* name, Rotation rotation, std::initializer_list<uint16_t> expected) {
    const PanelView view(picture, rotation);
    std::array<uint16_t, 6> actual;
    view.copyRgb565(view.toPanel(picture.area()), actual);
    TEST_ASSERT_EQUAL_HEX16_ARRAY_MESSAGE(expected.begin(), actual.data(), actual.size(), name);

    // Copying one pixel at a time must give the same picture.
    for (int y = 0; y < picture.height(); ++y) {
      for (int x = 0; x < picture.width(); ++x) {
        const PixelArea spot = view.toPanel({x, y, 1, 1});
        const PixelArea panel = view.toPanel(picture.area());
        uint16_t pixel = 0;
        view.copyRgb565(spot, {&pixel, 1});
        TEST_ASSERT_EQUAL_HEX16_MESSAGE(expected.begin()[spot.y * panel.width + spot.x], pixel, name);
      }
    }
  };
  assertPanelShows("not turned", Rotation::None, {R, G, B, W, K, K});
  assertPanelShows("quarter turn", Rotation::Quarter, {B, K, G, K, R, W});
  assertPanelShows("half turn", Rotation::Half, {K, K, W, B, G, R});
  assertPanelShows("three quarter turn", Rotation::ThreeQuarters, {W, R, K, G, K, B});
}

TEST_CASE("colors keep their shade in 16 bits", "[PanelView]") {
  Bitmap picture(1, 1);
  picture.pixels()[0] = 0xFFFFB520;
  uint16_t pixel = 0;
  PanelView(picture, Rotation::None).copyRgb565(picture.area(), {&pixel, 1});
  // 31 of 31 red, 45 of 63 green and 4 of 31 blue is 0xFDA4. The high byte is first in memory.
  TEST_ASSERT_EQUAL_HEX16(0xA4FD, pixel);
}
