#pragma once

#include "Localization.h"
#include "languages/German.h"
#include "languages/Spanish.h"

/** The languages of the tag. */
namespace Languages {

/** Needs no translations, because the screens are written in English. */
inline constexpr Language kEnglish{};

inline constexpr Language kGerman = kGermanTranslations;
inline constexpr Language kSpanish = kSpanishTranslations;

inline constexpr Language kAll[] = {kEnglish, kGerman, kSpanish};

}  // namespace Languages
