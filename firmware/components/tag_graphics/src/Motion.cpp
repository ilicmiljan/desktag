#include "Motion.h"

#include <algorithm>

namespace {

constexpr float kGazeShiftSeconds = 0.14f;

}  // namespace

float glance(float time, float holdSeconds, std::initializer_list<float> values) {
  const float holds = time / holdSeconds;
  const size_t step = static_cast<size_t>(holds);
  const float from = values.begin()[(step + values.size() - 1) % values.size()];
  const float to = values.begin()[step % values.size()];
  const float progress = std::min(1.0f, (holds - step) * holdSeconds / kGazeShiftSeconds);
  return from + (to - from) * progress * (2 - progress);
}
