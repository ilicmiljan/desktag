#include "TagRenderer.h"

#include <utility>

TagRenderer::TagRenderer(const Panel& panel, Look look)
    : look_(look), bitmap_(panel.width, panel.height), painter_(bitmap_), layoutBuilder_(panel, painter_) {}

void TagRenderer::show(const TagContent& content, Clock::time_point now) {
  layout_ = layoutBuilder_.build(content.headline, content.detail);
  palette_ = Palette::create(content.colors, look_);
  backdropIsOutdated_ = true;
  sceneAnimator_.show(content.scene, now);
}

PixelArea TagRenderer::render(Clock::time_point now) {
  const bool redrawsEverything = std::exchange(backdropIsOutdated_, false);
  if (redrawsEverything) drawBackdrop();
  drawScene(now);
  return redrawsEverything ? bitmap_.area() : layout_.sceneArea;
}

void TagRenderer::drawBackdrop() {
  painter_.begin(bitmap_.area());
  const Rect everything{0, 0, static_cast<float>(bitmap_.width()), static_cast<float>(bitmap_.height())};
  painter_.fillBox(everything, 0, palette_.background);
  drawDesk();
  drawText(layout_.headline, palette_.headline);
  drawText(layout_.detail, palette_.detail);
  painter_.end();
}

void TagRenderer::drawText(const TextBlock& block, Color color) {
  const TextStyle style{.weight = block.weight, .size = block.fontSize, .align = layout_.textAlign};
  float baseline = block.firstBaseline;
  for (const auto& line : block.lines) {
    painter_.drawText(line, {layout_.textX, baseline}, style, color);
    baseline += block.lineHeight;
  }
}

void TagRenderer::drawScene(Clock::time_point now) {
  const AnimatedScene animated = sceneAnimator_.animate(now, layout_.stage);
  const SceneFrame frame{
      .painter = painter_,
      .pose = animated.pose,
      .palette = palette_,
      .stage = layout_.stage,
      .time = animated.time,
      .entrance = animated.entrance,
  };

  const Rect sceneBox{0, 0, static_cast<float>(layout_.sceneArea.width), static_cast<float>(layout_.sceneArea.height)};
  painter_.begin(layout_.sceneArea);
  painter_.fillBox(sceneBox, 0, palette_.background);
  painter_.drawAt(layout_.character, [&] { sceneAnimator_.scene().draw(frame); });
  painter_.end();
}

void TagRenderer::drawDesk() { painter_.fillBox(layout_.desk, layout_.desk.height / 2, palette_.desk); }
