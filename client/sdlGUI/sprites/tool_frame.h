#pragma once

#include <cstdint>
#include <optional>
#include <vector>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "position.h"
#include "sdlGUI/utils.h"
#include "sprite.h"

class ToolFrame {
private:
    Sprite sprite;
    double angle;
    SDL2pp::Point pivot;

public:
    constexpr ToolFrame(const Sprite& s, double rotation, const SDL2pp::Point& rotation_pivot):
            sprite(s), angle(rotation), pivot(rotation_pivot) {}

    void draw(const RenderInfo& ctx, const SDL2pp::Point& anchor, bool flip) const;
};
