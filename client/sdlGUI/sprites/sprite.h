#pragma once

#include <cstdint>
#include <optional>
#include <vector>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "position.h"
#include "sdlGUI/utils.h"

struct RenderInfo;

struct DrawOpts {
    bool flip = false;
    std::optional<SDL_Color> tint = std::nullopt;
    int world_dy = 0;
    std::optional<int> scale = std::nullopt;
    double angle = 0.0;
    SDL2pp::Point pivot{0, 0};
    std::optional<Uint8> alpha = std::nullopt;
};

class Sprite {
private:
    SpriteId sprite_id;
    uint16_t x, y;
    uint16_t width, height;
    int16_t dx;
    int16_t dy;

public:
    constexpr Sprite(SpriteId id, uint16_t src_x, uint16_t src_y, uint16_t w, uint16_t h,
                     int16_t anchor_dx = 0, int16_t anchor_dy = 0):
            sprite_id(id), x(src_x), y(src_y), width(w), height(h), dx(anchor_dx), dy(anchor_dy) {}

    static Sprite from(SpriteId id, const SDL2pp::Rect& r, int anchor_dx = 0, int anchor_dy = 0);

    SpriteId get_sprite_id() const;
    int get_width() const;
    int get_height() const;
    int get_dx(bool flip = false) const;
    int get_dy() const;

    SDL2pp::Rect src() const;
    SDL2pp::Rect rect_at(int px, int py, int scale) const;

    void blit(const RenderInfo& ctx, const SDL2pp::Rect& dst, const DrawOpts& opts = {}) const;
    void draw(const RenderInfo& ctx, const SDL2pp::Point& origin, const DrawOpts& opts = {}) const;
    void draw_at(const RenderInfo& ctx, const Position& world, const DrawOpts& opts = {}) const;
    void draw_box(const RenderInfo& ctx, const SDL2pp::Rect& dst, int corner, int scale) const;
};