#pragma once

#include <TagRenderer.h>

#include "Screen.h"

/** The words on a screen, ready to be drawn. */
struct ScreenTexts {
  std::string_view headline;
  std::string_view detail;
};

/** Draws the screen it is given, one animation frame at a time. */
class ScreenRenderer {
 public:
  using Clock = TagRenderer::Clock;

  ScreenRenderer(const Panel& panel, Look look) : renderer_(panel, look) {}

  /** Changes to another screen, which must outlive the renderer. The first one needs its own colors. */
  void show(const Screen& screen, const ScreenTexts& texts, Clock::time_point now);

  /** Draws the next frame and returns the area that changed. Call show() first. */
  PixelArea render(Clock::time_point now) { return renderer_.render(now); }

  const Bitmap& bitmap() const { return renderer_.bitmap(); }

 private:
  TagRenderer renderer_;
  ColorScheme colors_;
};
