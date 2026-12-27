#include "Character.h"

#include <algorithm>
#include <cmath>

void Character::draw(const std::function<void()>& drawWorn) const {
  const Placement head{
      .x = pose_.headX,
      .y = kDeskY + pose_.headY,
      .angle = pose_.headTilt,
      .stretch = pose_.headStretch,
      .pivotY = kDeskY,
  };
  painter_.drawAt(head, [&] {
    if (palette_.head) drawHead(painter_, *palette_.head);
    if (pose_.blush > 0.02f) {
      for (const float side : kSides) drawBlush(side);
    }
    for (const float side : kSides) drawEye(side);
    if (pose_.browWeight > 0.05f) {
      for (const float side : kSides) drawBrow(side);
    }
    drawMouth();
    if (drawWorn) drawWorn();
  });
}

void Character::drawPaw(Point center, float angle) const {
  painter_.drawAt({.x = center.x, .y = center.y, .angle = angle},
                  [&] { painter_.fillBox({-14, -11, 28, 22}, 11, palette_.paw); });
}

void Character::drawRestingPaw(float x) const { drawPaw({x + pose_.headX, kDeskY - 7}); }

void Character::drawRestingPaws(float distance) const {
  for (const float side : kSides) drawRestingPaw(side * distance);
}

void Character::drawArm(float shoulderX, Point hand) const {
  painter_.stroke({{shoulderX, kDeskY + 14}, hand}, 20, palette_.paw);
  painter_.fillCircle(hand, 13, palette_.paw);
}

void Character::drawHead(Painter& painter, Color color) {
  Path head;
  head.moveTo({-73, 112})
      .lineTo({-71, 4})
      .cubicTo({-70, -44}, {-42, -66}, {0, -66})
      .cubicTo({42, -66}, {70, -44}, {71, 4})
      .lineTo({73, 112})
      .close();
  painter.fill(head, color);
}

void Character::drawBlush(float side) const {
  const Point center{side * (pose_.eyeOffset + 21) + pose_.gazeX * 0.5f, pose_.eyeY + 21 + pose_.gazeY * 0.5f};
  painter_.fillEllipse(center, 9.5f * pose_.blush, 6 * pose_.blush, palette_.blush);
}

void Character::drawEye(float side) const {
  const float scale = side < 0 ? pose_.leftEyeScale : pose_.rightEyeScale;
  const float width = pose_.eyeWidth * scale;
  const float height = pose_.eyeHeight * scale * pose_.eyeOpen;
  painter_.drawAt({.x = side * pose_.eyeOffset + pose_.gazeX, .y = pose_.eyeY + pose_.gazeY}, [&] {
    if (pose_.eyeOpen < Pose::kClosedEye) {
      drawClosedEye(width, height);
    } else {
      drawOpenEye(side, width, height);
    }
  });
}

void Character::drawOpenEye(float side, float width, float height) const {
  painter_.fillBox({-width / 2, -height / 2, width, height}, std::min(width, height) / 2, palette_.eye);

  if (pose_.eyeOpen > 0.5f && pose_.lidDrop < 0.4f) {
    const float drop = pose_.lidDrop * height * 0.75f;
    painter_.fillCircle({-width * 0.16f, -height * 0.22f + drop}, width * 0.2f, palette_.eyeHighlight);
    painter_.fillCircle({width * 0.18f, height * 0.16f + drop * 0.3f}, width * 0.1f, palette_.eyeHighlight);
  }
  if (pose_.lidDrop > 0.01f) drawEyelid(side, width, height);
}

void Character::drawClosedEye(float width, float height) const {
  const float closed = 1 - pose_.eyeOpen / Pose::kClosedEye;
  const float thickness = std::lerp(height, 7.5f, closed);
  const float halfWidth = (width * (1 + 0.16f * closed) - thickness) / 2;
  const float bend = pose_.eyeArc * 13 * closed;
  Path eye;
  eye.moveTo({-halfWidth, bend * 0.45f}).quadraticTo({0, -bend * 1.25f}, {halfWidth, bend * 0.45f});
  painter_.stroke(eye, std::max(5.0f, thickness), palette_.eye);
}

void Character::drawEyelid(float side, float width, float height) const {
  const float edge = width / 2 + 3;
  const float top = -height / 2 - 4;
  const float bottom = -height / 2 + pose_.lidDrop * height;
  const float tilt = std::tan(pose_.lidTilt) * edge * -side;
  painter_.fill({{-edge, top}, {edge, top}, {edge, bottom + tilt}, {-edge, bottom - tilt}}, palette_.eyelid);
}

void Character::drawBrow(float side) const {
  // A smaller or larger eye also moves its eyebrow, for a questioning look.
  const float lift = side < 0 ? (1 - pose_.leftEyeScale) * 30 : (1 - pose_.rightEyeScale) * 60;
  const float tilt = std::tan(pose_.browTilt) * 10 * -side;
  const float x = side * pose_.eyeOffset + pose_.gazeX * 0.6f;
  const float y = pose_.browY + pose_.eyeY + lift;
  painter_.stroke({{x - 9, y - tilt}, {x + 9, y + tilt}}, 5 * pose_.browWeight, palette_.eye);
}

void Character::drawMouth() const {
  constexpr int kSegments = 18;
  const float centerX = pose_.gazeX * 0.35f;
  const float gap = pose_.lowerLip - pose_.upperLip;
  const auto lipPoint = [&](int step, float curve) {
    const float progress = static_cast<float>(step) / kSegments;
    const float wobble = pose_.mouthWobble * std::sin(progress * kPi * 6);
    return Point{(progress - 0.5f) * pose_.mouthWidth + centerX,
                 pose_.mouthY + curve * 4 * progress * (1 - progress) + wobble};
  };

  Path mouth;
  for (int step = 0; step <= kSegments; ++step) mouth.lineTo(lipPoint(step, pose_.upperLip));
  if (std::abs(gap) > 1) {
    for (int step = kSegments; step >= 0; --step) mouth.lineTo(lipPoint(step, pose_.lowerLip));
    mouth.close();
    painter_.fill(mouth, palette_.eye);
  }
  painter_.stroke(mouth, 4.6f, palette_.eye);

  if (gap > 9) {
    const Point tongue{centerX, pose_.mouthY + pose_.lowerLip * 0.86f};
    painter_.fillEllipse(tongue, pose_.mouthWidth * 0.23f, gap * 0.2f, palette_.tongue);
  }
}
