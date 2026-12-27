#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "Painter.h"
#include "Panel.h"
#include "Scene.h"

/** Lines of text with their font and position, in pixels. */
struct TextBlock {
  std::vector<std::string> lines;
  FontWeight weight = FontWeight::Medium;
  float fontSize = 0;
  float lineHeight = 0;
  float firstBaseline = 0;
};

/** The position of everything on the tag, in pixels. */
struct Layout {
  Placement character;
  Stage stage;
  /** The part of the panel where the character moves. It ends at the desk edge. */
  PixelArea sceneArea;
  Rect desk;
  float textX = 0;
  TextAlign textAlign = TextAlign::Center;
  TextBlock headline;
  TextBlock detail;
};

/** Arranges the character and text on a panel, and picks the largest text that fits. */
class LayoutBuilder {
 public:
  /** The painter measures the text and must outlive the builder. */
  LayoutBuilder(const Panel& panel, const Painter& painter) : panel_(panel), painter_(painter) {}

  Layout build(std::string_view headline, std::string_view detail) const;

 private:
  /** Line height and baseline are relative to the font size. */
  struct TextRole {
    FontWeight weight;
    float lineHeight;
    float baseline;
  };
  struct FittedText {
    std::vector<std::string> lines;
    float fontSize = 0;
  };
  struct BoxLimits {
    float width;
    float height;
    float maxFontSize;
    /** How many times larger the text must get to justify a second line. */
    float secondLineGain;
  };
  struct CircleLimits {
    float top;
    float maxFontSize;
    bool allowTwoLines;
  };
  struct TextColumn {
    float width;
    float height;
    float maxHeadlineSize;
  };
  struct FittedColumn {
    FittedText headline;
    FittedText detail;
    float headlineHeight;
    float height;
  };

  static constexpr TextRole kHeadline{FontWeight::Bold, 0.94f, 0.8f};
  static constexpr TextRole kDetail{FontWeight::Medium, 1.12f, 0.86f};

  Layout buildRound(std::string_view headline, std::string_view detail) const;
  /** Text to the right of the character. */
  Layout buildSideBySide(std::string_view headline, std::string_view detail) const;
  /** Text below the character. */
  Layout buildStacked(std::string_view headline, std::string_view detail) const;

  FittedText fitInBox(std::string_view text, const TextRole& role, const BoxLimits& limits) const;
  /** Fits text between the sides of a round panel, below its middle. */
  FittedText fitInCircle(std::string_view text, const TextRole& role, const CircleLimits& limits) const;
  /** Sizes the detail first and gives the headline the rest. */
  FittedColumn fitColumn(std::string_view headline, std::string_view detail, const TextColumn& column) const;

  /** Every way to break the text into two lines, most even first. */
  std::vector<std::vector<std::string>> splitInTwo(std::string_view text, FontWeight weight) const;
  float widestLine(const std::vector<std::string>& lines, FontWeight weight) const;
  float maxDetailSize() const;

  static TextBlock place(FittedText text, const TextRole& role, float top);
  static void placeColumn(Layout& layout, FittedColumn column, float top);

  Panel panel_;
  const Painter& painter_;
};
