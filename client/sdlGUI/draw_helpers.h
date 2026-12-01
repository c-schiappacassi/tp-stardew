#pragma once

#include <algorithm>
#include <cmath>
#include <optional>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "position.h"
#include "render_info.h"
#include "sprite.h"
#include "utils.h"

inline constexpr int BOB_AMPLITUDE = 2;
inline constexpr double BOB_SPEED = 0.15;

SDL2pp::Rect rect_centered_on(const SDL2pp::Point& center, int w, int h);

bool on_screen(const RenderInfo& ctx, int world_x, int world_y, int radius_world);

bool on_screen(const RenderInfo& ctx, const Position& pos, int radius_world);

std::optional<float> depth_if_visible(const RenderInfo& ctx, const Position& pos, int radius_world,
                                      int y_offset = 0);

int bob_offset(const RenderInfo& ctx, int amplitude = BOB_AMPLITUDE, double speed = BOB_SPEED,
               double phase = 0.0);

SDL2pp::Rect scaled_rect(const SDL2pp::Rect& area, const Sprite& s, bool cover = false);

// Template: tiene que quedar en el header para poder instanciarse.
template <typename Color>
SDL_Color to_sdl(const Color& color) {
    return SDL_Color{static_cast<Uint8>(color.r), static_cast<Uint8>(color.g),
                     static_cast<Uint8>(color.b), 255};
}
