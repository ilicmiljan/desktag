#include "Path.h"

#include <algorithm>
#include <cmath>

namespace {

constexpr float kQuarterTurn = kPi / 2;

}  // namespace

Path::Path(std::initializer_list<Point> points) {
  for (const Point point : points) lineTo(point);
}

Path Path::roundedBox(const Rect& box, float topRadius, float bottomRadius) {
  const float right = box.x + box.width;
  const float bottom = box.y + box.height;
  const auto corner = [](Path& path, Point center, float radius, float startAngle) {
    path.arc(center, radius, radius, startAngle, startAngle + kQuarterTurn);
  };

  Path path;
  corner(path, {box.x + topRadius, box.y + topRadius}, topRadius, 2 * kQuarterTurn);
  corner(path, {right - topRadius, box.y + topRadius}, topRadius, 3 * kQuarterTurn);
  corner(path, {right - bottomRadius, bottom - bottomRadius}, bottomRadius, 0);
  corner(path, {box.x + bottomRadius, bottom - bottomRadius}, bottomRadius, kQuarterTurn);
  path.close();
  return path;
}

Path& Path::moveTo(Point point) {
  commands_.push_back(Command::MoveTo);
  points_.push_back(point);
  return *this;
}

Path& Path::lineTo(Point point) {
  commands_.push_back(commands_.empty() ? Command::MoveTo : Command::LineTo);
  points_.push_back(point);
  return *this;
}

Path& Path::quadraticTo(Point control, Point end) {
  const Point start = points_.back();
  const auto towardsControl = [control](Point from) {
    return Point{from.x + (control.x - from.x) * 2 / 3, from.y + (control.y - from.y) * 2 / 3};
  };
  return cubicTo(towardsControl(start), towardsControl(end), end);
}

Path& Path::cubicTo(Point control1, Point control2, Point end) {
  commands_.push_back(Command::CubicTo);
  points_.insert(points_.end(), {control1, control2, end});
  return *this;
}

Path& Path::arc(Point center, float radiusX, float radiusY, float startAngle, float endAngle) {
  const int segments = std::max(1, static_cast<int>(std::ceil((endAngle - startAngle) / kQuarterTurn)));
  const float step = (endAngle - startAngle) / segments;
  // Length of the control handles that makes a cubic curve follow a circle.
  const float handle = 4.0f / 3.0f * std::tan(step / 4);

  const auto pointAt = [&](float cosine, float sine) {
    return Point{center.x + cosine * radiusX, center.y + sine * radiusY};
  };
  lineTo(pointAt(std::cos(startAngle), std::sin(startAngle)));
  for (int segment = 0; segment < segments; ++segment) {
    const float from = startAngle + step * segment;
    const float to = from + step;
    const float cosFrom = std::cos(from), sinFrom = std::sin(from);
    const float cosTo = std::cos(to), sinTo = std::sin(to);
    cubicTo(pointAt(cosFrom - handle * sinFrom, sinFrom + handle * cosFrom),
            pointAt(cosTo + handle * sinTo, sinTo - handle * cosTo), pointAt(cosTo, sinTo));
  }
  return *this;
}

Path& Path::close() {
  commands_.push_back(Command::Close);
  return *this;
}
