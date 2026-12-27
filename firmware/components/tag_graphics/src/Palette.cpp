#include "Palette.h"

namespace {

constexpr Color kBlack{0x00, 0x00, 0x00};
constexpr Color kWhite{0xFF, 0xFF, 0xFF};
constexpr Color kTongue{0xFF, 0x7D, 0x8E};

}  // namespace

Palette Palette::create(const ColorScheme& colors, Look look) {
  const auto& [base, ink, blush, accent] = colors;

  // The character on black. The other looks change only what differs.
  Palette palette{
      .background = kBlack,
      .head = base,
      .eyelid = base,
      .eye = ink,
      .eyeHighlight = kWhite,
      .blush = blush,
      .tongue = kTongue,
      .paw = base.blendedWith(kWhite, 0.34f),
      .desk = base.blendedWith(kBlack, 0.6f),
      .colleague = base.blendedWith(kBlack, 0.3f),
      .object = kWhite,
      .objectShade = base.blendedWith(kWhite, 0.6f),
      .objectInk = ink,
      .accent = accent,
      .headline = base,
      .detail = kWhite,
  };

  switch (look) {
    case Look::Character:
      break;
    case Look::FaceOnly:
      palette.head = std::nullopt;
      palette.eyelid = kBlack;
      palette.eye = base;
      palette.blush = base.blendedWith(kBlack, 0.62f);
      palette.paw = base;
      palette.colleague = base.blendedWith(kBlack, 0.5f);
      palette.objectShade = base.blendedWith(kWhite, 0.35f);
      break;
    case Look::FullColor:
      palette.background = base;
      palette.head = base.blendedWith(kWhite, 0.26f);
      palette.eyelid = *palette.head;
      palette.paw = base.blendedWith(kWhite, 0.58f);
      palette.desk = ink;
      palette.colleague = base.blendedWith(ink, 0.28f);
      palette.objectShade = base.blendedWith(kWhite, 0.7f);
      palette.headline = ink;
      palette.detail = ink;
      break;
  }
  return palette;
}
