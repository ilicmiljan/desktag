#include <ScreenCatalog.h>
#include <unity.h>

#include "FacelessScreen.h"

namespace {

constexpr FacelessScreen kFree({.id = "free", .headline = "Free"});
constexpr FacelessScreen kBusy({.id = "busy", .headline = "Busy"});
constexpr const Screen* kTestScreens[] = {&kFree, &kBusy};
constexpr ScreenCatalog kCatalog(kTestScreens);

}  // namespace

TEST_CASE("screen is found by its whole id", "[ScreenCatalog]") {
  TEST_ASSERT_EQUAL_PTR(&kBusy, kCatalog.find("busy"));
  TEST_ASSERT_NULL(kCatalog.find("bus"));
  TEST_ASSERT_NULL(kCatalog.find("Busy"));
  TEST_ASSERT_NULL(kCatalog.find(""));
}
