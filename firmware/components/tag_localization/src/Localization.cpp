#include "Localization.h"

std::optional<std::string> Localization::translate(std::string_view english, const TextValues& values) const {
  std::string_view rest = translate(english);
  std::string text;
  while (true) {
    const size_t start = rest.find('{');
    const size_t end = rest.find('}', start);
    if (end == std::string_view::npos) break;

    const auto value = values.find(rest.substr(start + 1, end - start - 1));
    if (value == values.end()) return std::nullopt;
    text.append(rest.substr(0, start)).append(value->second);
    rest.remove_prefix(end + 1);
  }
  text.append(rest);
  return text;
}
