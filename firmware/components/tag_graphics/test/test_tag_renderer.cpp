#include <TagRenderer.h>
#include <esp_system.h>
#include <unity.h>

#include <functional>
#include <vector>

using namespace std::chrono_literals;

namespace {

constexpr TagRenderer::Clock::time_point kStart{1h};
constexpr ColorScheme kColors{.base = {0, 255, 0}, .ink = {0, 50, 0}, .blush = {255, 0, 0}, .accent = {255, 255, 0}};
constexpr Panel kPanel = Panels::kWaffle.turnedSideways();

class FakeScene final : public Scene {
 public:
  explicit FakeScene(std::function<void(const SceneFrame&)> draw) : draw_(std::move(draw)) {}
  Pose pose(float, const Stage&) const override { return {}; }
  void draw(const SceneFrame& frame) const override { draw_(frame); }

 private:
  std::function<void(const SceneFrame&)> draw_;
};

/** Paints as far as a scene can reach. */
void paintEverything(const SceneFrame& frame, Color color) {
  frame.painter.fillBox({-999, -999, 1999, 1999}, 0, color);
}

bool isFirstSecond(const SceneFrame& frame) { return frame.time < 1; }

struct Frame {
  PixelArea changedArea;
  Bitmap picture;
};

/** Draws one frame per second, and shows the next detail text before each of them. */
std::vector<Frame> drawDetails(const Scene& scene, std::initializer_list<const char*> details) {
  TagRenderer renderer(kPanel, Look::Character);
  std::vector<Frame> frames;
  auto now = kStart;
  for (const char* detail : details) {
    renderer.show({.headline = "Busy", .detail = detail, .scene = scene, .colors = kColors}, now);
    const PixelArea changedArea = renderer.render(now);
    frames.push_back({changedArea, renderer.bitmap()});
    now += 1s;
  }
  return frames;
}

/** Shows the scene once and draws two frames, one second apart. */
std::vector<Frame> drawTwice(const Scene& scene) {
  TagRenderer renderer(kPanel, Look::Character);
  renderer.show({.headline = "Busy", .detail = "Until 3", .scene = scene, .colors = kColors}, kStart);
  std::vector<Frame> frames;
  for (const auto now : {kStart, kStart + 1s}) {
    const PixelArea changedArea = renderer.render(now);
    frames.push_back({changedArea, renderer.bitmap()});
  }
  return frames;
}

int countChangedPixels(const Bitmap& before, const Bitmap& after, const PixelArea& area) {
  int changed = 0;
  for (int y = area.y; y < area.bottom(); ++y) {
    for (int x = area.x; x < area.right(); ++x) {
      const int index = y * after.width() + x;
      if (before.pixels()[index] != after.pixels()[index]) ++changed;
    }
  }
  return changed;
}

/** The memory that is still in use after changing the text many times. */
int bytesLostByChangingText() {
  const FakeScene scene([](const SceneFrame& frame) { paintEverything(frame, frame.palette.object); });
  TagRenderer renderer(kPanel, Look::Character);
  const auto changeText = [&] {
    for (const char* detail : {"Until 3", "Until 4", "Until 5", "Until 6", "Until 7"}) {
      renderer.show({.headline = "Busy", .detail = detail, .scene = scene, .colors = kColors}, kStart);
      for (int frame = 0; frame < 3; ++frame) renderer.render(kStart);
    }
  };
  changeText();  // ThorVG keeps some memory for the next drawings.
  const int before = esp_get_free_heap_size();
  changeText();
  const int after = esp_get_free_heap_size();
  return before - after;
}

}  // namespace

TEST_CASE("first frame changes the panel and the next ones only the scene", "[TagRenderer]") {
  const FakeScene scene([](const SceneFrame& frame) {
    paintEverything(frame, isFirstSecond(frame) ? Color{255, 0, 0} : Color{0, 0, 255});
  });
  const auto frames = drawTwice(scene);
  const auto& [firstArea, firstPicture] = frames[0];
  const auto& [secondArea, secondPicture] = frames[1];
  TEST_ASSERT_EQUAL(kPanel.width, firstArea.width);
  TEST_ASSERT_EQUAL(kPanel.height, firstArea.height);
  TEST_ASSERT_LESS_THAN(kPanel.width, secondArea.width);

  const int changedInside = countChangedPixels(firstPicture, secondPicture, secondArea);
  const int changedAnywhere = countChangedPixels(firstPicture, secondPicture, firstPicture.area());
  TEST_ASSERT_EQUAL_MESSAGE(secondArea.width * secondArea.height, changedInside, "inside the returned area");
  TEST_ASSERT_EQUAL_MESSAGE(0, changedAnywhere - changedInside, "outside the returned area");
}

TEST_CASE("each frame starts with an empty scene", "[TagRenderer]") {
  const FakeScene scene([](const SceneFrame& frame) {
    if (isFirstSecond(frame)) paintEverything(frame, {255, 255, 255});
  });
  const auto frames = drawTwice(scene);
  TEST_ASSERT_EQUAL_HEX32(0xFFFFFFFF, frames[0].picture.pixels()[0]);
  TEST_ASSERT_EQUAL_HEX32(0xFF000000, frames[1].picture.pixels()[0]);
}

TEST_CASE("new text is drawn even when the scene stays the same", "[TagRenderer]") {
  const FakeScene scene([](const SceneFrame&) {});
  const auto frames = drawDetails(scene, {"Until 3", "Until 4"});
  const auto& [area, picture] = frames[1];
  TEST_ASSERT_EQUAL(kPanel.width, area.width);
  TEST_ASSERT_GREATER_THAN(0, countChangedPixels(frames[0].picture, picture, area));
}

TEST_CASE("changing the text does not use up the memory", "[TagRenderer]") {
  TEST_ASSERT_INT_WITHIN(100, 0, bytesLostByChangingText());
}
