#include "ScreenRenderer.h"

void ScreenRenderer::show(const Screen& screen, const ScreenTexts& texts, Clock::time_point now) {
  colors_ = screen.info().colors.value_or(colors_);
  renderer_.show({.headline = texts.headline, .detail = texts.detail, .scene = screen, .colors = colors_}, now);
}
