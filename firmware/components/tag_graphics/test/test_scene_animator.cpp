#include <SceneAnimator.h>
#include <unity.h>

using namespace std::chrono_literals;

namespace {

constexpr SceneAnimator::Clock::time_point kStart{1h};
constexpr Stage kStage{.halfWidth = 100, .exitSide = 1};

/** A face that does not move on its own. */
class StillScene final : public Scene {
 public:
  explicit StillScene(const Pose& pose) : pose_(pose) {}
  Pose pose(float, const Stage&) const override { return pose_; }
  void draw(const SceneFrame&) const override {}

 private:
  Pose pose_;
};

}  // namespace

TEST_CASE("face moves to the next scene", "[SceneAnimator]") {
  const StillScene high({.mouthY = 10});
  const StillScene low({.mouthY = 30});
  SceneAnimator animator;
  animator.show(high, kStart);
  TEST_ASSERT_EQUAL_FLOAT(10, animator.animate(kStart, kStage).pose.mouthY);

  animator.show(low, kStart);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 10, animator.animate(kStart, kStage).pose.mouthY);
  const float halfway = animator.animate(kStart + 100ms, kStage).pose.mouthY;
  TEST_ASSERT_GREATER_THAN_FLOAT(10, halfway);
  TEST_ASSERT_LESS_THAN_FLOAT(30, halfway);
  TEST_ASSERT_EQUAL_FLOAT(30, animator.animate(kStart + 500ms, kStage).pose.mouthY);
}

TEST_CASE("objects appear after a scene change", "[SceneAnimator]") {
  const StillScene first({.mouthY = 10});
  const StillScene second({.mouthY = 30});
  SceneAnimator animator;
  animator.show(first, kStart);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 0, animator.animate(kStart, kStage).entrance);
  TEST_ASSERT_EQUAL_FLOAT(1, animator.animate(kStart + 1s, kStage).entrance);

  animator.show(first, kStart + 1s);
  TEST_ASSERT_EQUAL_FLOAT(1, animator.animate(kStart + 1s, kStage).entrance);
  animator.show(second, kStart + 1s);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 0, animator.animate(kStart + 1s, kStage).entrance);
}

TEST_CASE("eyes blink now and then", "[SceneAnimator]") {
  const StillScene scene({.mouthY = 10});
  SceneAnimator animator;
  animator.show(scene, kStart);
  int openFrames = 0;
  int shutFrames = 0;
  for (auto time = 0ms; time < 10s; time += 20ms) {
    const float eyeOpen = animator.animate(kStart + time, kStage).pose.eyeOpen;
    if (eyeOpen == 1) ++openFrames;
    if (eyeOpen < Pose::kClosedEye) ++shutFrames;
  }
  TEST_ASSERT_GREATER_THAN(400, openFrames);
  TEST_ASSERT_GREATER_THAN(0, shutFrames);
}

TEST_CASE("scene change during another one continues from the current face", "[SceneAnimator]") {
  const StillScene high({.mouthY = 10});
  const StillScene low({.mouthY = 30});
  const StillScene lowest({.mouthY = 40});
  SceneAnimator animator;
  animator.show(high, kStart);
  animator.animate(kStart, kStage);

  animator.show(low, kStart);
  const float halfway = animator.animate(kStart + 100ms, kStage).pose.mouthY;
  animator.show(lowest, kStart + 100ms);
  TEST_ASSERT_FLOAT_WITHIN(0.01f, halfway, animator.animate(kStart + 100ms, kStage).pose.mouthY);
}

TEST_CASE("closed eyes do not blink", "[SceneAnimator]") {
  const StillScene smiling({.eyeOpen = 0, .eyeArc = 1});
  SceneAnimator animator;
  animator.show(smiling, kStart);
  for (auto time = 0ms; time < 10s; time += 20ms) {
    TEST_ASSERT_EQUAL_FLOAT(1, animator.animate(kStart + time, kStage).pose.eyeArc);
  }
}

TEST_CASE("movement is still smooth after a month", "[SceneAnimator]") {
  const StillScene scene(Pose{});
  SceneAnimator animator;
  animator.show(scene, kStart);
  const auto later = kStart + 30 * 24h + 30min;
  const float frame = animator.animate(later + 20ms, kStage).time - animator.animate(later, kStage).time;
  TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.02f, frame);
}
