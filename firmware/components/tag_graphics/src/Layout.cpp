#include "Layout.h"

#include <algorithm>
#include <cmath>

// The proportions in this file are design choices.

namespace {

/** Target height of the small text, readable when standing at the desk. */
constexpr float kDetailSizeMm = 3.5f;
/** In character units. */
constexpr float kDeskThickness = 6.5f;
/** Space between the desk edge and the text, in character units. */
constexpr float kDeskMargin = 6;
/** Space above the middle of the face, in character units. */
constexpr float kHeadroom = 100;
/** From the top of the scene to the desk edge, in character units. */
constexpr float kSceneHeight = kHeadroom + kDeskY;

bool hasDescender(std::string_view text) { return text.find_first_of("gjpqy") != std::string_view::npos; }

/** Places the character with its desk edge on a whole pixel, so the edge is sharp. */
void placeCharacter(Layout& layout, float x, float y, float scale, float sceneWidth) {
  const float deskY = std::round(y + kDeskY * scale);
  layout.character = {.x = x, .y = deskY, .scale = scale, .pivotY = kDeskY};
  layout.stage = {.halfWidth = x / scale, .exitSide = 1};
  layout.sceneArea = {0, 0, static_cast<int>(sceneWidth), static_cast<int>(deskY)};
}

/** The desk is at the feet of the character, which must be placed first. */
void placeDesk(Layout& layout, float x, float width) {
  layout.desk = {x, layout.character.y, width, kDeskThickness * layout.character.scale};
}

}  // namespace

Layout LayoutBuilder::build(std::string_view headline, std::string_view detail) const {
  if (panel_.isRound) return buildRound(headline, detail);
  return panel_.width > panel_.height ? buildSideBySide(headline, detail) : buildStacked(headline, detail);
}

Layout LayoutBuilder::buildRound(std::string_view headline, std::string_view detail) const {
  const float diameter = panel_.width;
  const float scale = diameter * 0.49f / kSceneHeight;

  Layout layout;
  placeCharacter(layout, diameter / 2, diameter * 0.04f + kHeadroom * scale, scale, diameter);
  placeDesk(layout, diameter * 0.05f, diameter * 0.9f);
  layout.textX = diameter / 2;
  layout.textAlign = TextAlign::Center;

  const float textTop = layout.desk.y + kDeskMargin * scale + diameter * 0.012f;
  const float headlineSpace = diameter * 0.2f;
  FittedText fittedHeadline =
      fitInCircle(headline, kHeadline, {.top = textTop, .maxFontSize = headlineSpace, .allowTwoLines = false});
  const float headlineTop = textTop + std::max(0.0f, headlineSpace - fittedHeadline.fontSize) * 0.45f;
  const float headlineHeight = fittedHeadline.fontSize * (hasDescender(headline) ? 1.0f : 0.9f);
  const float detailTop = std::max(textTop + headlineSpace * 0.93f, headlineTop + headlineHeight);

  layout.headline = place(std::move(fittedHeadline), kHeadline, headlineTop);
  layout.detail =
      place(fitInCircle(detail, kDetail, {.top = detailTop, .maxFontSize = maxDetailSize(), .allowTwoLines = true}),
            kDetail, detailTop);
  return layout;
}

Layout LayoutBuilder::buildSideBySide(std::string_view headline, std::string_view detail) const {
  const float width = panel_.width;
  const float height = panel_.height;
  const float padding = panel_.cornerRadius * 0.36f;
  const float columnWidth = width * 0.47f;
  // The largest scale that leaves room for 200 by 176 character units.
  const float scale = std::min((columnWidth - padding * 0.6f) / 200, (height - padding * 2) / 176);
  // More is drawn above the face than below it, so the face is a little below the middle.
  const float faceY = height / 2 + 17 * scale;

  Layout layout;
  layout.textX = columnWidth + padding;
  layout.textAlign = TextAlign::Left;
  placeCharacter(layout, padding * 0.5f + columnWidth / 2, faceY, scale, layout.textX - 2);
  layout.stage.exitSide = -1;
  placeDesk(layout, padding * 0.9f, columnWidth - padding * 0.8f);

  FittedColumn column = fitColumn(headline, detail,
                                  {
                                      .width = width - columnWidth - padding * 1.9f,
                                      .height = height - padding * 2.4f,
                                      .maxHeadlineSize = height * 0.42f,
                                  });
  const float top = (height - column.height) / 2;
  placeColumn(layout, std::move(column), top);
  return layout;
}

Layout LayoutBuilder::buildStacked(std::string_view headline, std::string_view detail) const {
  const float width = panel_.width;
  const float height = panel_.height;
  const float padding = panel_.cornerRadius * 0.36f;
  // The largest scale that leaves room for 206 by 170 character units.
  const float scale = std::min(width / 206, height * 0.56f / 170);

  // The desk stays at the same height on every screen, so only the character appears to move.
  Layout layout;
  layout.textX = width / 2;
  layout.textAlign = TextAlign::Center;
  placeCharacter(layout, width / 2, padding * 0.8f + kHeadroom * scale, scale, width);
  placeDesk(layout, padding * 0.8f, width - padding * 1.6f);

  FittedColumn column = fitColumn(headline, detail,
                                  {
                                      .width = width - padding * 2,
                                      .height = height - (kSceneHeight + kDeskMargin) * scale - padding * 1.9f,
                                      .maxHeadlineSize = width * 0.39f,
                                  });
  const float textTop = layout.desk.y + kDeskMargin * scale;
  const float freeSpace = std::max(0.0f, height - padding * 0.8f - textTop - column.height);
  placeColumn(layout, std::move(column), textTop + freeSpace * 0.46f);
  return layout;
}

LayoutBuilder::FittedText LayoutBuilder::fitInBox(std::string_view text, const TextRole& role,
                                                  const BoxLimits& limits) const {
  if (text.empty()) return {};
  const auto fit = [&](std::vector<std::string> lines) {
    const float size = std::min({limits.maxFontSize, limits.width / widestLine(lines, role.weight),
                                 limits.height / (lines.size() * role.lineHeight)});
    return FittedText{std::move(lines), size};
  };

  FittedText oneLine = fit({std::string(text)});
  auto splits = splitInTwo(text, role.weight);
  if (splits.empty()) return oneLine;
  FittedText twoLines = fit(std::move(splits.front()));
  return twoLines.fontSize > oneLine.fontSize * limits.secondLineGain ? twoLines : oneLine;
}

LayoutBuilder::FittedText LayoutBuilder::fitInCircle(std::string_view text, const TextRole& role,
                                                     const CircleLimits& limits) const {
  if (text.empty()) return {};
  constexpr float kMinFontSize = 4;
  constexpr float kFontSizeStep = 0.5f;
  const float radius = panel_.width / 2.0f;

  const auto fitsAt = [&](const std::vector<float>& relativeWidths, float size) {
    for (size_t line = 0; line < relativeWidths.size(); ++line) {
      // The circle gets narrower towards the bottom, so the bottom of the line decides.
      const float belowMiddle = limits.top + size * (line * role.lineHeight + 0.92f) - radius;
      if (belowMiddle >= radius) return false;
      const float circleWidth = 2 * std::sqrt(radius * radius - belowMiddle * belowMiddle);
      if (relativeWidths[line] * size > circleWidth - radius * 0.13f) return false;
    }
    return true;
  };

  std::vector<std::vector<std::string>> options;
  if (limits.allowTwoLines) options = splitInTwo(text, role.weight);
  options.insert(options.begin(), {std::string(text)});

  FittedText best{options.front(), 0};
  for (auto& lines : options) {
    std::vector<float> widths;
    for (const auto& line : lines) widths.push_back(painter_.relativeTextWidth(line, role.weight));

    float size = limits.maxFontSize;
    while (size > kMinFontSize && !fitsAt(widths, size)) size -= kFontSizeStep;

    // Avoid leaving one short word on the second line unless the text gets much larger.
    const bool hasShortLastLine = widths.size() > 1 && widths[1] < widths[0] * 0.5f;
    if (size > best.fontSize * (hasShortLastLine ? 1.5f : 1.1f)) best = {std::move(lines), size};
  }
  return best;
}

LayoutBuilder::FittedColumn LayoutBuilder::fitColumn(std::string_view headline, std::string_view detail,
                                                     const TextColumn& column) const {
  FittedText fittedDetail = fitInBox(detail, kDetail,
                                     {
                                         .width = column.width,
                                         .height = column.height * 0.48f,
                                         .maxFontSize = maxDetailSize(),
                                         .secondLineGain = 1.12f,
                                     });
  const float detailHeight = fittedDetail.fontSize * fittedDetail.lines.size() * kDetail.lineHeight;

  FittedText fittedHeadline = fitInBox(headline, kHeadline,
                                       {
                                           .width = column.width,
                                           .height = (column.height - detailHeight) * 0.94f,
                                           .maxFontSize = column.maxHeadlineSize,
                                           .secondLineGain = 1.3f,
                                       });
  const float spaceBelow = hasDescender(headline) ? 0.13f : 0.02f;
  const float headlineHeight =
      fittedHeadline.fontSize * (fittedHeadline.lines.size() * kHeadline.lineHeight + spaceBelow);

  return {std::move(fittedHeadline), std::move(fittedDetail), headlineHeight, headlineHeight + detailHeight};
}

std::vector<std::vector<std::string>> LayoutBuilder::splitInTwo(std::string_view text, FontWeight weight) const {
  std::vector<std::vector<std::string>> splits;
  for (size_t space = text.find(' '); space != std::string_view::npos; space = text.find(' ', space + 1)) {
    splits.push_back({std::string(text.substr(0, space)), std::string(text.substr(space + 1))});
  }
  std::ranges::stable_sort(splits, {}, [&](const auto& lines) { return widestLine(lines, weight); });
  return splits;
}

float LayoutBuilder::widestLine(const std::vector<std::string>& lines, FontWeight weight) const {
  float widest = 0;
  for (const auto& line : lines) widest = std::max(widest, painter_.relativeTextWidth(line, weight));
  return widest;
}

float LayoutBuilder::maxDetailSize() const { return kDetailSizeMm * panel_.pixelsPerMm(); }

TextBlock LayoutBuilder::place(FittedText text, const TextRole& role, float top) {
  return {
      .lines = std::move(text.lines),
      .weight = role.weight,
      .fontSize = text.fontSize,
      .lineHeight = text.fontSize * role.lineHeight,
      .firstBaseline = top + text.fontSize * role.baseline,
  };
}

void LayoutBuilder::placeColumn(Layout& layout, FittedColumn column, float top) {
  layout.headline = place(std::move(column.headline), kHeadline, top);
  layout.detail = place(std::move(column.detail), kDetail, top + column.headlineHeight);
}
