#include <ScreenRenderer.h>
#include <unity.h>

#include "FacelessScreen.h"

namespace {

constexpr ScreenRenderer::Clock::time_point kStart{std::chrono::hours(1)};

constexpr FacelessScreen kGreen({.id = "green",
                                 .headline = "Green",
                                 .colors = ColorScheme{.base = {0, 255, 0}, .ink = {}, .blush = {}, .accent = {}}});
constexpr FacelessScreen kRed({.id = "red",
                               .headline = "Red",
                               .colors = ColorScheme{.base = {255, 0, 0}, .ink = {}, .blush = {}, .accent = {}}});
constexpr FacelessScreen kColorless({.id = "colorless", .headline = "Colorless"});

/** The background after showing the screens in turn. It has the base color in this look. */
uint32_t backgroundAfter(std::initializer_list<const Screen*> screens) {
  ScreenRenderer renderer(Panels::kWaffle, Look::FullColor);
  for (const Screen* screen : screens)
    renderer.show(*screen, {.headline = screen->info().headline, .detail = {}}, kStart);
  renderer.render(kStart);
  return renderer.bitmap().pixels()[0];
}

}  // namespace

TEST_CASE("screen without colors keeps the current ones", "[ScreenRenderer]") {
  TEST_ASSERT_EQUAL_HEX32(0xFF00FF00, backgroundAfter({&kGreen, &kColorless}));
  TEST_ASSERT_EQUAL_HEX32(0xFFFF0000, backgroundAfter({&kGreen, &kRed, &kColorless}));
}
