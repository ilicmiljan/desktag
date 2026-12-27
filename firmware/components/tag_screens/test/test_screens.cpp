#include <ScreenRenderer.h>
#include <Screens.h>
#include <unity.h>

#include <string>

using namespace std::chrono_literals;

namespace {

constexpr ScreenRenderer::Clock::time_point kStart{1h};

/** The corner of the scene is empty on every screen. */
bool hasDrawing(const Bitmap& bitmap, const PixelArea& scene) {
  for (int y = 0; y < scene.height; ++y) {
    for (int x = 0; x < scene.width; ++x) {
      if (bitmap.pixels()[y * bitmap.width() + x] != bitmap.pixels()[0]) return true;
    }
  }
  return false;
}

std::string invisibleScreens(const Panel& panel, Look look) {
  ScreenRenderer renderer(panel, look);
  std::string invisible;
  for (const Screen* screen : kScreenCatalog.screens()) {
    renderer.show(*screen, {.headline = screen->info().headline, .detail = screen->info().detail}, kStart);
    renderer.render(kStart);
    const PixelArea scene = renderer.render(kStart + 1s);
    if (!hasDrawing(renderer.bitmap(), scene)) invisible += std::string(screen->info().id) + " ";
  }
  return invisible;
}

}  // namespace

TEST_CASE("blending reaches every expression", "[Screens]") {
  const Stage stage{.halfWidth = 100, .exitSide = 1};
  for (const Screen* screen : kScreenCatalog.screens()) {
    const Pose pose = screen->pose(1.3f, stage);
    TEST_ASSERT_TRUE_MESSAGE(Pose{}.blendedWith(pose, 1) == pose, screen->info().id);
  }
}

TEST_CASE("every screen is visible in every look", "[Screens]") {
  for (const Panel& panel : Panels::kAll) {
    for (const Look look : {Look::Character, Look::FaceOnly, Look::FullColor}) {
      const std::string invisible = invisibleScreens(panel, look);
      TEST_ASSERT_TRUE_MESSAGE(invisible.empty(), invisible.c_str());
    }
  }
}
