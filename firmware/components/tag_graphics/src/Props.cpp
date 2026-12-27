#include "Props.h"

namespace Props {

void drawHeart(Painter& painter, float size, Color color) {
  Path heart;
  heart.moveTo({0, size})
      .cubicTo({-size * 1.6f, -size * 0.1f}, {-size * 0.8f, -size * 1.1f}, {0, -size * 0.35f})
      .cubicTo({size * 0.8f, -size * 1.1f}, {size * 1.6f, -size * 0.1f}, {0, size});
  painter.fill(heart, color);
}

void drawSymbol(Painter& painter, std::string_view symbol, float size, Color color) {
  const TextStyle style{.weight = FontWeight::Bold, .size = size, .align = TextAlign::Center};
  painter.drawText(symbol, {0, size * 0.35f}, style, color);
}

void drawSpeechBubble(Painter& painter, float width, float height, Color color) {
  const float left = -width / 2;
  const float bottom = height / 2;
  painter.fillBox({left, -height / 2, width, height}, 13, color);
  painter.fill({{left + 5, bottom - 9}, {left - 5, bottom + 8}, {left + 19, bottom - 2}}, color);
}

void drawHeadband(Painter& painter, float radiusX, float radiusY, float width, Color color) {
  Path band;
  band.arc({0, 0}, radiusX, radiusY, kPi * 1.02f, kPi * 1.98f);
  painter.stroke(band, width, color);
}

}  // namespace Props
