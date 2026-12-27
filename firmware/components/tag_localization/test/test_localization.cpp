#include <Localization.h>
#include <unity.h>

#include <string>

namespace {

constexpr Translation kGerman[] = {
    {"Lunch", "Mittagspause"}, {"Back at {time}", "Zurück um {time}"}, {"{name} until {time}", "Bis {time} {name}"}};

void assertText(const char* expected, const std::optional<std::string>& actual) {
  TEST_ASSERT_TRUE_MESSAGE(actual.has_value(), expected);
  TEST_ASSERT_EQUAL_STRING(expected, actual->c_str());
}

}  // namespace

TEST_CASE("text is translated or stays in English", "[Localization]") {
  const Localization german(kGerman);
  TEST_ASSERT_EQUAL_STRING("Mittagspause", std::string(german.translate("Lunch")).c_str());
  TEST_ASSERT_EQUAL_STRING("Deadline", std::string(german.translate("Deadline")).c_str());
}

TEST_CASE("values fill the placeholders of the translated text", "[Localization]") {
  const Localization german(kGerman);
  assertText("Zurück um 13:30", german.translate("Back at {time}", {{"time", "13:30"}}));
  assertText("Bis 3 Sam", german.translate("{name} until {time}", {{"name", "Sam"}, {"time", "3"}}));
  assertText("Mittagspause", german.translate("Lunch", {{"time", "13:30"}}));
}

TEST_CASE("missing value gives no text", "[Localization]") {
  const Localization german(kGerman);
  TEST_ASSERT_FALSE(german.translate("Back at {time}", {{"name", "Sam"}}).has_value());
}

TEST_CASE("braces in a value are kept", "[Localization]") {
  const Localization german(kGerman);
  assertText("Zurück um {name}", german.translate("Back at {time}", {{"time", "{name}"}, {"name", "Sam"}}));
}

TEST_CASE("single braces stay in the text", "[Localization]") {
  const Localization german(kGerman);
  assertText("Not } a { value", german.translate("Not } a { value", {}));
}
