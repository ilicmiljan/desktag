#pragma once

#include <memory>
#include <string_view>

#include "Bitmap.h"
#include "Color.h"
#include "Geometry.h"
#include "Path.h"

namespace tvg {
struct Matrix;
struct Shape;
struct SwCanvas;
struct Text;
}  // namespace tvg

enum class FontWeight { Medium, Bold };
enum class TextAlign { Left, Center };

struct TextStyle {
  FontWeight weight = FontWeight::Medium;
  /** Font size in pixels. */
  float size = 0;
  TextAlign align = TextAlign::Left;
};

/** Where and how a group of shapes is drawn. */
struct Placement {
  float x = 0;
  float y = 0;
  float scale = 1;
  /** Clockwise, in radians. */
  float angle = 0;
  /** Above 1 is taller and thinner, below 1 is shorter and wider. */
  float stretch = 1;
  /** The point (0, pivotY) of the group lands on (x, y). The group turns and stretches around it. */
  float pivotY = 0;
};

/** Draws shapes and text into a bitmap. ThorVG does the rendering and is only visible to Painter.cpp. */
class Painter {
 public:
  explicit Painter(Bitmap& target);
  ~Painter();
  Painter(const Painter&) = delete;
  Painter& operator=(const Painter&) = delete;

  /** Starts a drawing that changes only the pixels inside `area`. */
  void begin(const PixelArea& area);
  /** Renders everything drawn since begin(). */
  void end();

  void fill(const Path& path, Color color);
  void fillBox(const Rect& box, float radius, Color color);
  void fillCircle(Point center, float radius, Color color);
  void fillEllipse(Point center, float radiusX, float radiusY, Color color);

  /** Draws along the path, with round ends and corners. */
  void stroke(const Path& path, float width, Color color);

  /** Draws one line of text with its baseline at `position`. */
  void drawText(std::string_view text, Point position, const TextStyle& style, Color color);
  /** Width of one line of text in pixels, at a font size of 1 px. */
  float relativeTextWidth(std::string_view text, FontWeight weight) const;

  /** Runs `draw` with its coordinates moved, turned and scaled. Skips it when scaled to nothing. */
  template <typename Draw>
  void drawAt(const Placement& placement, Draw&& draw) {
    if (placement.scale <= kInvisibleScale) return;
    const Transform outer = transform_;
    transform_ = outer.placedAt(placement);
    draw();
    transform_ = outer;
  }

 private:
  /** Maps x to `xToX * x + yToX * y + offsetX`, and y in the same way. */
  struct Transform {
    float xToX = 1, yToX = 0, offsetX = 0;
    float xToY = 0, yToY = 1, offsetY = 0;

    /** Applies a placement inside this transform. */
    Transform placedAt(const Placement& placement) const;
    tvg::Matrix toMatrix() const;
  };

  static constexpr float kInvisibleScale = 0.01f;

  void addFilled(tvg::Shape* shape, Color color);

  std::unique_ptr<tvg::SwCanvas> canvas_;
  /** Used only to measure text. */
  tvg::Text* measuredText_;
  Transform transform_;
};
