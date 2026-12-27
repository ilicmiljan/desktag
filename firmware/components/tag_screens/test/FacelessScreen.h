#pragma once

#include <Screen.h>

/** Not one of the real screens, so that the tests still pass when those change. */
class FacelessScreen final : public Screen {
 public:
  using Screen::Screen;
  Pose pose(float, const Stage&) const override { return {}; }
  void draw(const SceneFrame&) const override {}
};
