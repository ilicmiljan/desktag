#pragma once

#include <algorithm>

#include "ScreenCatalog.h"
#include "screens/BrbScreen.h"
#include "screens/BusyScreen.h"
#include "screens/CallScreen.h"
#include "screens/CoffeeScreen.h"
#include "screens/ComingScreen.h"
#include "screens/DeadlineScreen.h"
#include "screens/FiveMinutesScreen.h"
#include "screens/FocusScreen.h"
#include "screens/FreeScreen.h"
#include "screens/GoneScreen.h"
#include "screens/KnockedScreen.h"
#include "screens/LunchScreen.h"
#include "screens/MeetingScreen.h"
#include "screens/OotoScreen.h"
#include "screens/QuickScreen.h"
#include "screens/SorryScreen.h"
#include "screens/UrgentScreen.h"
#include "screens/WfhScreen.h"

// To add a screen, include its header above and list it here.
inline constexpr const Screen* kScreens[] = {
    &kFreeScreen,    &kCoffeeScreen,

    &kQuickScreen,   &kBrbScreen,    &kLunchScreen,       &kMeetingScreen,

    &kBusyScreen,    &kFocusScreen,  &kCallScreen,        &kDeadlineScreen,

    &kWfhScreen,     &kOotoScreen,   &kGoneScreen,

    &kKnockedScreen, &kComingScreen, &kFiveMinutesScreen, &kSorryScreen,    &kUrgentScreen,
};

/** Every screen the tag can show. */
inline constexpr ScreenCatalog kScreenCatalog(kScreens);

static_assert(std::ranges::all_of(kScreens,
                                  [](const Screen* screen) {
                                    return kScreenCatalog.find(screen->info().id) == screen;
                                  }),
              "Two screens have the same id");
