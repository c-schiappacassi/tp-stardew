#pragma once

#include <cstdint>
#include <string>

#include <SDL2/SDL.h>

#include "../../render_info.h"

namespace chat_font {
constexpr int GLYPH_W = 5;
constexpr int GLYPH_H = 9;
constexpr int CAP_H = 7;
constexpr int GLYPH_GAP = 1;

const uint8_t* glyph_of(char ch);

int width(const std::string& text, int px);

int height(int px);

void draw(const RenderInfo& ctx, const std::string& text, int x, int y, int px,
          const SDL_Color& color);
}  // namespace chat_font
