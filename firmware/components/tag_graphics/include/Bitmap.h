#pragma once

#include <cstdint>
#include <vector>

#include "Geometry.h"

/** An image in memory, with 32-bit 0xAARRGGBB pixels stored row by row. */
class Bitmap {
 public:
  Bitmap(int width, int height)
      : width_(width), height_(height), pixels_(static_cast<size_t>(width) * static_cast<size_t>(height)) {}

  int width() const { return width_; }
  int height() const { return height_; }
  PixelArea area() const { return {0, 0, width_, height_}; }

  uint32_t* pixels() { return pixels_.data(); }
  const uint32_t* pixels() const { return pixels_.data(); }

 private:
  int width_;
  int height_;
  std::vector<uint32_t> pixels_;
};
