#pragma once

#include <algorithm>
#include <span>
#include <string_view>

#include "Screen.h"

/** A list of screens. */
class ScreenCatalog {
 public:
  /** The screens must outlive the catalog. */
  constexpr explicit ScreenCatalog(std::span<const Screen* const> screens) : screens_(screens) {}

  /** Returns null when there is no screen with this id. */
  constexpr const Screen* find(std::string_view id) const {
    const auto match = std::ranges::find_if(screens_, [id](const Screen* screen) { return id == screen->info().id; });
    return match == screens_.end() ? nullptr : *match;
  }

  constexpr std::span<const Screen* const> screens() const { return screens_; }

 private:
  std::span<const Screen* const> screens_;
};
