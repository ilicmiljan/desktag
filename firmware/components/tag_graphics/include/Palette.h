#pragma once

#include <optional>

#include "Color.h"

enum class Look {
  /** A colored character on black. */
  Character,
  /** Only the face, on black. */
  FaceOnly,
  /** The whole panel in the base color. */
  FullColor,
};

/** The colors that a palette is made from. */
struct ColorScheme {
  Color base;
  /** Dark partner of the base color, for eyes and text. */
  Color ink;
  Color blush;
  /** Highlight for small details. */
  Color accent;
};

/** The color of every part of the drawing. */
struct Palette {
  Color background;
  /** Empty when the look has no head shape. */
  std::optional<Color> head;
  /** Color behind the eyes, used to paint the eyelids. */
  Color eyelid;
  Color eye;
  Color eyeHighlight;
  Color blush;
  Color tongue;
  Color paw;
  Color desk;
  Color colleague;
  Color object;
  Color objectShade;
  Color objectInk;
  Color accent;
  Color headline;
  Color detail;

  static Palette create(const ColorScheme& colors, Look look);
};
