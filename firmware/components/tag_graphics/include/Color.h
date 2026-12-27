#pragma once

#include <cstdint>

struct Color {
  uint8_t red = 0;
  uint8_t green = 0;
  uint8_t blue = 0;

  /** Takes a color written as 0xRRGGBB. */
  static constexpr Color fromHex(uint32_t rgb) {
    return {static_cast<uint8_t>(rgb >> 16), static_cast<uint8_t>(rgb >> 8), static_cast<uint8_t>(rgb)};
  }

  /** Blends towards `other`: 0 keeps this color, 1 gives the other one. */
  constexpr Color blendedWith(Color other, float amount) const {
    const auto mix = [amount](uint8_t from, uint8_t to) {
      return static_cast<uint8_t>(from + (to - from) * amount + 0.5f);
    };
    return {mix(red, other.red), mix(green, other.green), mix(blue, other.blue)};
  }

  bool operator==(const Color&) const = default;
};
