#include <Languages.h>
#include <unity.h>

#include <set>
#include <string>
#include <string_view>

namespace {

/** The placeholders of a text, such as "{time}". */
std::multiset<std::string> placeholdersOf(std::string_view text) {
  std::multiset<std::string> placeholders;
  for (size_t start = text.find('{'); start != std::string_view::npos; start = text.find('{', start + 1)) {
    placeholders.emplace(text.substr(start, text.find('}', start) - start + 1));
  }
  return placeholders;
}

}  // namespace

TEST_CASE("translations have the same placeholders", "[Languages]") {
  for (const Language& language : Languages::kAll) {
    for (const auto& [english, translated] : language) {
      const std::string texts = std::string(english) + " / " + std::string(translated);
      TEST_ASSERT_TRUE_MESSAGE(placeholdersOf(english) == placeholdersOf(translated), texts.c_str());
    }
  }
}
