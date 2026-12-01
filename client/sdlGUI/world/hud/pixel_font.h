#pragma once

#include <cstdint>
#include <string>

#include <SDL2/SDL.h>

#include "../../render_info.h"

namespace pixel_font {
    constexpr int GLYPH_W = 3;
    constexpr int GLYPH_H = 5;
    constexpr int GLYPH_GAP = 1;

    inline constexpr SDL_Color TEXT_COLOR{255, 255, 255, 255};
    inline constexpr SDL_Color SHADOW_COLOR{60, 30, 10, 255};

    const uint8_t* glyph_of(char ch);

    int width(const std::string& text, int px);

    int height(int px);

    void draw(const RenderInfo& ctx, const std::string& text, int x, int y, int px, const SDL_Color& color);

    void draw_shadowed(const RenderInfo& ctx, const std::string& text, int x, int y, int px);
}
