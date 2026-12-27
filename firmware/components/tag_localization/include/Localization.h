#pragma once

#include <algorithm>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <string_view>

/** Values for the placeholders in a text, such as "13:30" for "time" in "Back at {time}". */
using TextValues = std::map<std::string, std::string, std::less<>>;

/** An English text in another language, with the same placeholders. */
struct Translation {
  std::string_view english;
  std::string_view translated;
};

/** Every translation into one language. */
using Language = std::span<const Translation>;

/** Translates texts from English. */
class Localization {
 public:
  constexpr explicit Localization(Language language) : language_(language) {}

  /** Returns the text unchanged when it has no translation. */
  constexpr std::string_view translate(std::string_view english) const {
    const auto translation = std::ranges::find(language_, english, &Translation::english);
    return translation == language_.end() ? english : translation->translated;
  }

  /** Also fills in the values. Returns nothing when a value is missing. */
  std::optional<std::string> translate(std::string_view english, const TextValues& values) const;

 private:
  Language language_;
};
