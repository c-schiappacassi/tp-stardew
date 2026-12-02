#pragma once

#include <cstdint>
#include <optional>
#include <vector>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "position.h"
#include "sdlGUI/utils.h"
#include "sprite.h"


class AnimatedFrame {
private:
    Sprite sprite;
    bool flip;
    LayerOffsets offsets;

public:
    AnimatedFrame(const Sprite& s, bool flipped, const LayerOffsets& layer_offsets = {});

    const Sprite& get_sprite() const;
    bool is_flipped() const;
    const LayerOffsets& get_offsets() const;

    void draw_at(const RenderInfo& ctx, const Position& world, DrawOpts opts = {}) const;
};


struct ClipFrame {
    AnimatedFrame frame;
    int duration_ms;
};

struct Clip {
    std::vector<ClipFrame> sequence;
    bool loop = false;
};
