#pragma once

#include <cstdint>
#include <optional>
#include <vector>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "position.h"
#include "sprite.h"


class FlippableSprite {
private:
    Sprite sprite;
    bool flip;

public:
    explicit constexpr FlippableSprite(const Sprite& s, bool flipped = false):
            sprite(s), flip(flipped) {}

    const Sprite& get_sprite() const;
    bool is_flipped() const;

    void draw_at(const RenderInfo& ctx, const Position& world, DrawOpts opts = {}) const;
};