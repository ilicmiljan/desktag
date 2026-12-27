#pragma once

#include <cstdint>
#include <initializer_list>
#include <span>
#include <vector>

#include "Geometry.h"

/** An outline made of lines and curves, for Painter to fill or stroke. */
class Path {
 public:
  enum class Command : uint8_t { MoveTo, LineTo, CubicTo, Close };

  Path() = default;
  /** Connects the points with straight lines. */
  Path(std::initializer_list<Point> points);
  /** A box with different corners at the top and bottom. */
  static Path roundedBox(const Rect& box, float topRadius, float bottomRadius);

  Path& moveTo(Point point);
  /** Starts the outline when it is still empty. */
  Path& lineTo(Point point);
  Path& quadraticTo(Point control, Point end);
  Path& cubicTo(Point control1, Point control2, Point end);
  /** Follows an ellipse clockwise between two angles in radians, starting from the right. */
  Path& arc(Point center, float radiusX, float radiusY, float startAngle, float endAngle);
  Path& close();

  /** MoveTo and LineTo use one point, CubicTo uses three and Close uses none. */
  std::span<const Command> commands() const { return commands_; }
  std::span<const Point> points() const { return points_; }

 private:
  std::vector<Command> commands_;
  std::vector<Point> points_;
};
