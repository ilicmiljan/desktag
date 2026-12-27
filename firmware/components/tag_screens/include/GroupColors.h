#pragma once

#include <Palette.h>

/** Screens that give the same answer to "can I talk to you?" share their colors. */
namespace GroupColors {

inline constexpr ColorScheme kYes{
    .base = Color::fromHex(0x48E070),
    .ink = Color::fromHex(0x052B14),
    .blush = Color::fromHex(0xFF8F9C),
    .accent = Color::fromHex(0xFFE14D),
};
inline constexpr ColorScheme kSoon{
    .base = Color::fromHex(0xFFB520),
    .ink = Color::fromHex(0x3A1F00),
    .blush = Color::fromHex(0xFF7A4F),
    .accent = Color::fromHex(0xFF5B45),
};
inline constexpr ColorScheme kNo{
    .base = Color::fromHex(0xFF4F45),
    .ink = Color::fromHex(0x3A0508),
    .blush = Color::fromHex(0xC9182E),
    .accent = Color::fromHex(0xFFC93D),
};
inline constexpr ColorScheme kAway{
    .base = Color::fromHex(0x9A86FF),
    .ink = Color::fromHex(0x170B4D),
    .blush = Color::fromHex(0xFF8FD0),
    .accent = Color::fromHex(0xFFD84D),
};

}  // namespace GroupColors
