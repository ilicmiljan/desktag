#include "Painter.h"

#include <thorvg.h>

#include <cassert>
#include <cmath>
#include <string>

// The build creates these symbols for the EMBED_FILES in CMakeLists.txt.
extern const char mediumFontStart[] asm("_binary_Fredoka_Medium_ttf_start");
extern const char mediumFontEnd[] asm("_binary_Fredoka_Medium_ttf_end");
extern const char boldFontStart[] asm("_binary_Fredoka_Bold_ttf_start");
extern const char boldFontEnd[] asm("_binary_Fredoka_Bold_ttf_end");

namespace {

/** ThorVG sizes fonts in points, at 96 dots per inch. */
constexpr float kPointsPerPixel = 72.0f / 96.0f;

/** Stops on a mistake in how ThorVG is used, which it reports only through its results. */
void check([[maybe_unused]] tvg::Result result) { assert(result == tvg::Result::Success); }

const char* fontName(FontWeight weight) { return weight == FontWeight::Bold ? "bold" : "medium"; }

void loadFont(FontWeight weight, std::string_view file) {
  check(tvg::Text::load(fontName(weight), file.data(), file.size()));
}

tvg::Shape* createShape(const Path& path) {
  tvg::Shape* shape = tvg::Shape::gen();
  auto point = path.points().begin();
  for (const Path::Command command : path.commands()) {
    switch (command) {
      case Path::Command::MoveTo:
        shape->moveTo(point[0].x, point[0].y);
        point += 1;
        break;
      case Path::Command::LineTo:
        shape->lineTo(point[0].x, point[0].y);
        point += 1;
        break;
      case Path::Command::CubicTo:
        shape->cubicTo(point[0].x, point[0].y, point[1].x, point[1].y, point[2].x, point[2].y);
        point += 3;
        break;
      case Path::Command::Close:
        shape->close();
        break;
    }
  }
  return shape;
}

}  // namespace

Painter::Painter(Bitmap& target) {
  check(tvg::Initializer::init());
  loadFont(FontWeight::Medium, {mediumFontStart, mediumFontEnd});
  loadFont(FontWeight::Bold, {boldFontStart, boldFontEnd});
  measuredText_ = tvg::Text::gen();
  canvas_.reset(tvg::SwCanvas::gen());
  check(canvas_->target(target.pixels(), target.width(), target.width(), target.height(), tvg::ColorSpace::ARGB8888));
}

Painter::~Painter() {
  tvg::Paint::rel(measuredText_);
  canvas_.reset();
  tvg::Initializer::term();
}

void Painter::begin(const PixelArea& area) {
  transform_ = {};
  // ThorVG refuses a new viewport once its shapes have been changed, so this comes before remove().
  check(canvas_->viewport(area.x, area.y, area.width, area.height));
  // Deletes the shapes of the last drawing. The canvas owns every shape that is added to it.
  check(canvas_->remove());
}

void Painter::end() {
  check(canvas_->draw());
  check(canvas_->sync());
}

void Painter::fill(const Path& path, Color color) { addFilled(createShape(path), color); }

void Painter::fillBox(const Rect& box, float radius, Color color) {
  tvg::Shape* shape = tvg::Shape::gen();
  shape->appendRect(box.x, box.y, box.width, box.height, radius, radius);
  addFilled(shape, color);
}

void Painter::fillCircle(Point center, float radius, Color color) { fillEllipse(center, radius, radius, color); }

void Painter::fillEllipse(Point center, float radiusX, float radiusY, Color color) {
  tvg::Shape* shape = tvg::Shape::gen();
  shape->appendCircle(center.x, center.y, radiusX, radiusY);
  addFilled(shape, color);
}

void Painter::stroke(const Path& path, float width, Color color) {
  tvg::Shape* shape = createShape(path);
  shape->strokeWidth(width);
  shape->strokeCap(tvg::StrokeCap::Round);
  shape->strokeJoin(tvg::StrokeJoin::Round);
  shape->strokeFill(color.red, color.green, color.blue);
  shape->transform(transform_.toMatrix());
  canvas_->add(shape);
}

void Painter::drawText(std::string_view text, Point position, const TextStyle& style, Color color) {
  tvg::Text* paint = tvg::Text::gen();
  paint->font(fontName(style.weight));
  paint->size(style.size * kPointsPerPixel);
  paint->text(std::string(text).c_str());
  paint->fill(color.red, color.green, color.blue);

  tvg::TextMetrics metrics;
  paint->metrics(metrics);
  if (style.align == TextAlign::Center) paint->align(0.5f, 0);
  // ThorVG places the top of the line at the origin.
  paint->transform(transform_.placedAt({.x = position.x, .y = position.y - metrics.ascent}).toMatrix());
  canvas_->add(paint);
}

float Painter::relativeTextWidth(std::string_view text, FontWeight weight) const {
  constexpr float kMeasuredSize = 100;
  measuredText_->font(fontName(weight));
  measuredText_->size(kMeasuredSize * kPointsPerPixel);

  const std::string line(text);
  const char* next = line.c_str();
  float width = 0;
  while (*next != '\0') {
    tvg::GlyphMetrics glyph;
    // Measures one character and moves `next` to the one after it.
    if (measuredText_->metrics(next, glyph, &next) == tvg::Result::Success) {
      width += glyph.advance;
    } else {
      ++next;  // Not valid UTF-8.
    }
  }
  return width / kMeasuredSize;
}

Painter::Transform Painter::Transform::placedAt(const Placement& placement) const {
  const float cosine = std::cos(placement.angle);
  const float sine = std::sin(placement.angle);
  const float scaleX = placement.scale * (2 - placement.stretch);
  const float scaleY = placement.scale * placement.stretch;

  Transform result{
      .xToX = (xToX * cosine + yToX * sine) * scaleX,
      .yToX = (yToX * cosine - xToX * sine) * scaleY,
      .offsetX = xToX * placement.x + yToX * placement.y + offsetX,
      .xToY = (xToY * cosine + yToY * sine) * scaleX,
      .yToY = (yToY * cosine - xToY * sine) * scaleY,
      .offsetY = xToY * placement.x + yToY * placement.y + offsetY,
  };
  result.offsetX -= result.yToX * placement.pivotY;
  result.offsetY -= result.yToY * placement.pivotY;
  return result;
}

tvg::Matrix Painter::Transform::toMatrix() const {
  return {
      .e11 = xToX,
      .e12 = yToX,
      .e13 = offsetX,
      .e21 = xToY,
      .e22 = yToY,
      .e23 = offsetY,
      .e31 = 0,
      .e32 = 0,
      .e33 = 1,
  };
}

void Painter::addFilled(tvg::Shape* shape, Color color) {
  shape->fill(color.red, color.green, color.blue);
  shape->transform(transform_.toMatrix());
  canvas_->add(shape);
}
