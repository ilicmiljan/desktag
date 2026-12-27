#pragma once

#include <cmath>

/** The size and shape of the display, in the orientation it is viewed in. */
struct Panel {
  int width;
  int height;
  float diagonalInches;
  /** Corner radius of the glass in pixels. */
  float cornerRadius;
  bool isRound;

  float pixelsPerMm() const {
    constexpr float kMmPerInch = 25.4f;
    const float diagonal = isRound ? width : std::hypot(static_cast<float>(width), static_cast<float>(height));
    return diagonal / (diagonalInches * kMmPerInch);
  }

  constexpr Panel turnedSideways() const {
    Panel turned = *this;
    turned.width = height;
    turned.height = width;
    return turned;
  }
};

/** The panels of the supported boards. */
namespace Panels {

// The corner radius is an estimate until a board has been measured.
inline constexpr Panel kWaffle{
    .width = 280, .height = 456, .diagonalInches = 1.64f, .cornerRadius = 44, .isRound = false};
inline constexpr Panel kPancake{
    .width = 412, .height = 412, .diagonalInches = 1.46f, .cornerRadius = 206, .isRound = true};

/** Every panel, and every shape it has when it is turned. */
inline constexpr Panel kAll[] = {kWaffle, kWaffle.turnedSideways(), kPancake};

}  // namespace Panels
