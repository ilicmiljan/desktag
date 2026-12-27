#pragma once

#include <string_view>

#include "Painter.h"

/** Objects used by more than one scene. All are drawn around the origin. */
namespace Props {

void drawHeart(Painter& painter, float size, Color color);

/** A bold character, such as "?". */
void drawSymbol(Painter& painter, std::string_view symbol, float size, Color color);

/** Speech bubble with its tail at the lower left. */
void drawSpeechBubble(Painter& painter, float width, float height, Color color);

/** Band over the head, for headphones and headsets. */
void drawHeadband(Painter& painter, float radiusX, float radiusY, float width, Color color);

}  // namespace Props
