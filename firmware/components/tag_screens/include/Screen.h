#pragma once

#include <Palette.h>
#include <Scene.h>

#include <optional>

/** The texts and colors of a screen. */
struct ScreenInfo {
  /** Unique name, to find the screen in a catalog. */
  const char* id;
  /** Large text, readable from a distance. */
  const char* headline;
  /** Small text, readable at the desk. It can have placeholders for values, such as "Back at {time}". */
  const char* detail = "";
  /** Leave it out to keep the colors of the screen that was showing before. */
  std::optional<ColorScheme> colors = {};
};

/** Something the tag can show. Every screen has its own class, which draws its face. */
class Screen : public Scene {
 public:
  constexpr explicit Screen(const ScreenInfo& info) : info_(info) {}

  constexpr const ScreenInfo& info() const { return info_; }

 private:
  ScreenInfo info_;
};
