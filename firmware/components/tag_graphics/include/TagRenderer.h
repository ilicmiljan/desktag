#pragma once

#include <chrono>
#include <string_view>

#include "Bitmap.h"
#include "Layout.h"
#include "Painter.h"
#include "Palette.h"
#include "Panel.h"
#include "Scene.h"
#include "SceneAnimator.h"

/** What the tag shows. Only read during TagRenderer::show(), except for the scene, which must outlive the renderer. */
struct TagContent {
  std::string_view headline;
  std::string_view detail;
  const Scene& scene;
  const ColorScheme& colors;
};

/** Draws the tag into a bitmap, one animation frame at a time. */
class TagRenderer {
 public:
  using Clock = std::chrono::steady_clock;

  TagRenderer(const Panel& panel, Look look);

  /** Changes the content. The face moves to its new expression and new objects appear. */
  void show(const TagContent& content, Clock::time_point now);

  /** Draws the next frame and returns the area that changed. Call show() first. */
  PixelArea render(Clock::time_point now);

  const Bitmap& bitmap() const { return bitmap_; }

 private:
  void drawBackdrop();
  void drawText(const TextBlock& block, Color color);
  void drawScene(Clock::time_point now);
  void drawDesk();

  Look look_;
  Bitmap bitmap_;
  Painter painter_;
  LayoutBuilder layoutBuilder_;
  SceneAnimator sceneAnimator_;

  Layout layout_;
  Palette palette_;
  bool backdropIsOutdated_ = false;
};
