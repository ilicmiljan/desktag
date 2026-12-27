#include <Palette.h>
#include <unity.h>

namespace {

constexpr ColorScheme kColors{.base = {0, 200, 0}, .ink = {0, 40, 0}, .blush = {200, 0, 0}, .accent = {200, 200, 0}};

struct NamedLook {
  const char* name;
  Look look;
};
constexpr NamedLook kLooks[] = {
    {"Character", Look::Character}, {"FaceOnly", Look::FaceOnly}, {"FullColor", Look::FullColor}};

}  // namespace

TEST_CASE("texts and eyes are visible in every look", "[Palette]") {
  for (const auto& [name, look] : kLooks) {
    const Palette palette = Palette::create(kColors, look);
    TEST_ASSERT_FALSE_MESSAGE(palette.headline == palette.background, name);
    TEST_ASSERT_FALSE_MESSAGE(palette.detail == palette.background, name);
    TEST_ASSERT_FALSE_MESSAGE(palette.eye == palette.head.value_or(palette.background), name);
  }
}

TEST_CASE("eyelids have the color behind the eyes", "[Palette]") {
  for (const auto& [name, look] : kLooks) {
    const Palette palette = Palette::create(kColors, look);
    TEST_ASSERT_TRUE_MESSAGE(palette.eyelid == palette.head.value_or(palette.background), name);
  }
}
