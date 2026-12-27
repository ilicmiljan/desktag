#pragma once

#include <cstdint>
#include <span>

#include "Bitmap.h"

/** How far the tag is turned clockwise from upright. */
enum class Rotation { None, Quarter, Half, ThreeQuarters };

/** Reads an upright picture the way a turned panel needs it. */
class PanelView {
 public:
  PanelView(const Bitmap& picture, Rotation rotation);

  /** Where an area of the picture is on the panel. */
  PixelArea toPanel(const PixelArea& area) const;

  /** Copies an area of the panel as 16-bit RGB565 colors, high byte first. */
  void copyRgb565(const PixelArea& panelArea, std::span<uint16_t> target) const;

 private:
  const Bitmap& picture_;
  Rotation rotation_;
};
