#include <Languages.h>
#include <Layout.h>
#include <Screens.h>
#include <unity.h>

#include <algorithm>
#include <cmath>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace {

/** Long values, because their length varies. */
const TextValues kExampleValues{{"time", "12:30 PM"}, {"date", "Wed 30 Sep"}, {"name", "Alexandra"}};

/** Every text of the screens, in English. */
std::set<std::string> screenTexts() {
  std::set<std::string> texts;
  for (const Screen* screen : kScreenCatalog.screens()) texts.insert({screen->info().headline, screen->info().detail});
  return texts;
}

/** Translates a text and fills it with the example values. */
std::string exampleOf(const Localization& localization, const std::string& english) {
  const auto example = localization.translate(english, kExampleValues);
  TEST_ASSERT_TRUE_MESSAGE(example.has_value(), english.c_str());
  return *example;
}

struct ExampleTexts {
  std::string headline;
  std::string detail;
};

/** The texts of every screen in every language. */
std::vector<ExampleTexts> allExampleTexts() {
  std::vector<ExampleTexts> texts;
  for (const Language& language : Languages::kAll) {
    const Localization localization(language);
    for (const Screen* screen : kScreenCatalog.screens()) {
      texts.push_back(
          {exampleOf(localization, screen->info().headline), exampleOf(localization, screen->info().detail)});
    }
  }
  return texts;
}

/** The placeholders of a text, such as "{time}". */
std::multiset<std::string> placeholdersOf(std::string_view text) {
  std::multiset<std::string> placeholders;
  for (size_t start = text.find('{'); start != std::string_view::npos; start = text.find('{', start + 1)) {
    placeholders.emplace(text.substr(start, text.find('}', start) - start + 1));
  }
  return placeholders;
}

/** Splits UTF-8 text into its characters, without spaces. */
std::set<std::string> charactersOf(std::string_view text) {
  std::set<std::string> characters;
  while (!text.empty()) {
    size_t length = 1;
    while (length < text.size() && (text[length] & 0xC0) == 0x80) ++length;
    if (text[0] != ' ') characters.emplace(text.substr(0, length));
    text.remove_prefix(length);
  }
  return characters;
}

bool isVisible(const std::string& character, FontWeight weight) {
  Bitmap bitmap(60, 60);
  Painter painter(bitmap);
  painter.begin(bitmap.area());
  painter.fillBox({0, 0, 60, 60}, 0, {0, 0, 0});
  painter.drawText(character, {10, 45}, {.weight = weight, .size = 40}, {255, 255, 255});
  painter.end();
  const uint32_t background = bitmap.pixels()[0];
  return std::any_of(bitmap.pixels(), bitmap.pixels() + 60 * 60, [&](uint32_t pixel) { return pixel != background; });
}

bool isReadable(const TextBlock& block, const Layout& layout, const Panel& panel, const Painter& painter) {
  constexpr float kSmallestFontSize = 12;
  for (size_t line = 0; line < block.lines.size(); ++line) {
    const float width = painter.relativeTextWidth(block.lines[line], block.weight) * block.fontSize;
    const float right = layout.textX + (layout.textAlign == TextAlign::Center ? width / 2 : width);
    const float baseline = block.firstBaseline + line * block.lineHeight;
    if (block.fontSize <= kSmallestFontSize || right >= panel.width || baseline >= panel.height) return false;

    const float radius = panel.width / 2.0f;
    if (panel.isRound && std::hypot(right - radius, baseline - radius) >= radius) return false;
  }
  return true;
}

/** Lists the texts that are too small, too long or on top of each other. */
std::string unreadableTexts(const Panel& panel, const std::vector<ExampleTexts>& texts) {
  Bitmap bitmap(1, 1);
  const Painter painter(bitmap);
  const LayoutBuilder builder(panel, painter);
  std::string unreadable;
  for (const auto& [headline, detail] : texts) {
    const Layout layout = builder.build(headline, detail);
    const float lastHeadlineBaseline =
        layout.headline.firstBaseline + (layout.headline.lines.size() - 1) * layout.headline.lineHeight;
    const bool overlaps = !detail.empty() && lastHeadlineBaseline >= layout.detail.firstBaseline;
    if (overlaps || !isReadable(layout.headline, layout, panel, painter) ||
        !isReadable(layout.detail, layout, panel, painter)) {
      unreadable += "\n  " + headline + " / " + detail;
    }
  }
  return unreadable;
}

}  // namespace

TEST_CASE("every text has a translation", "[Languages]") {
  std::string missing;
  for (const Language& language : Languages::kAll) {
    if (language.empty()) continue;  // English
    for (const std::string& text : screenTexts()) {
      if (std::ranges::find(language, text, &Translation::english) != language.end()) continue;
      missing += "\n  " + text + ", in the language of " + std::string(language.front().translated);
    }
  }
  TEST_ASSERT_TRUE_MESSAGE(missing.empty(), ("No translation for:" + missing).c_str());
}

TEST_CASE("translations have the same placeholders", "[Languages]") {
  for (const Language& language : Languages::kAll) {
    for (const auto& [english, translated] : language) {
      const std::string texts = std::string(english) + " / " + std::string(translated);
      TEST_ASSERT_TRUE_MESSAGE(placeholdersOf(english) == placeholdersOf(translated), texts.c_str());
    }
  }
}

TEST_CASE("font has every letter", "[Languages]") {
  std::map<std::string, std::string> textsByCharacter;
  for (const auto& [headline, detail] : allExampleTexts()) {
    for (const std::string& text : {headline, detail}) {
      for (const std::string& character : charactersOf(text)) textsByCharacter.emplace(character, text);
    }
  }
  for (const auto& [character, text] : textsByCharacter) {
    const std::string message = character + " in " + text;
    TEST_ASSERT_TRUE_MESSAGE(isVisible(character, FontWeight::Medium), message.c_str());
    TEST_ASSERT_TRUE_MESSAGE(isVisible(character, FontWeight::Bold), message.c_str());
  }
}

TEST_CASE("text is readable and stays on the panel", "[Languages]") {
  const std::vector<ExampleTexts> texts = allExampleTexts();
  for (const Panel& panel : Panels::kAll) {
    const std::string unreadable = unreadableTexts(panel, texts);
    TEST_ASSERT_TRUE_MESSAGE(unreadable.empty(), unreadable.c_str());
  }
}
