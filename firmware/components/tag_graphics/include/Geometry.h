#pragma once

#include <numbers>

inline constexpr float kPi = std::numbers::pi_v<float>;

struct Point {
  float x = 0;
  float y = 0;
};

struct Rect {
  float x = 0;
  float y = 0;
  float width = 0;
  float height = 0;
};

/** A block of whole pixels. */
struct PixelArea {
  int x = 0;
  int y = 0;
  int width = 0;
  int height = 0;

  int right() const { return x + width; }
  int bottom() const { return y + height; }

  /** The smallest area around this one whose edges are all multiples of `step`. */
  PixelArea alignedTo(int step) const {
    const int left = x / step * step;
    const int top = y / step * step;
    const int newRight = (right() + step - 1) / step * step;
    const int newBottom = (bottom() + step - 1) / step * step;
    return {left, top, newRight - left, newBottom - top};
  }
};
