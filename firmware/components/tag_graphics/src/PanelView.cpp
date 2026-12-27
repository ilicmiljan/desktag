#include "PanelView.h"

#include <bit>
#include <cstddef>

namespace {

uint16_t toRgb565(uint32_t argb) {
  const uint32_t rgb565 = (argb >> 8 & 0xF800) | (argb >> 5 & 0x07E0) | (argb >> 3 & 0x001F);
  return std::byteswap(static_cast<uint16_t>(rgb565));  // The panel expects the high byte first.
}

}  // namespace

PanelView::PanelView(const Bitmap& picture, Rotation rotation) : picture_(picture), rotation_(rotation) {}

PixelArea PanelView::toPanel(const PixelArea& area) const {
  const int width = picture_.width();
  const int height = picture_.height();
  switch (rotation_) {
    case Rotation::None:
      return area;
    case Rotation::Quarter:
      return {area.y, width - area.right(), area.height, area.width};
    case Rotation::Half:
      return {width - area.right(), height - area.bottom(), area.width, area.height};
    case Rotation::ThreeQuarters:
      return {height - area.bottom(), area.x, area.height, area.width};
  }
  return area;
}

void PanelView::copyRgb565(const PixelArea& panelArea, std::span<uint16_t> target) const {
  const ptrdiff_t width = picture_.width();
  const ptrdiff_t height = picture_.height();

  // The picture pixel at the top left of the panel, and the steps to the next column and row of the panel.
  ptrdiff_t origin = 0, columnStep = 1, rowStep = width;
  switch (rotation_) {
    case Rotation::None:
      break;
    case Rotation::Quarter:
      origin = width - 1, columnStep = width, rowStep = -1;
      break;
    case Rotation::Half:
      origin = width * height - 1, columnStep = -1, rowStep = -width;
      break;
    case Rotation::ThreeQuarters:
      origin = width * (height - 1), columnStep = -width, rowStep = 1;
      break;
  }

  auto out = target.begin();
  for (int row = panelArea.y; row < panelArea.bottom(); ++row) {
    ptrdiff_t index = origin + row * rowStep + panelArea.x * columnStep;
    for (int column = 0; column < panelArea.width; ++column, index += columnStep) {
      *out++ = toRgb565(picture_.pixels()[index]);
    }
  }
}
