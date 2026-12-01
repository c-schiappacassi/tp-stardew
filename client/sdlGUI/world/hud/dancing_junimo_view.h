#pragma once

#include <algorithm>
#include <array>
#include <cstddef>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "../../clip_player.h"
#include "../../utils.h"

#include "ui_box.h"

class DancingJunimoView {
private:
    static constexpr int BASE_SCALE = 5;

    static constexpr double HOP_RATIO = 0.20;
    static constexpr std::array<int, 8> SWAY{0, -1, -1, 0, 0, 1, 1, 0};
    static constexpr double SWAY_RATIO = 0.08;

    double nx;
    double ny;
    SDL_Color tint;
    int tier;
    JunimoState dance;
    double appear_ms;
    bool mirrored;

    ClipPlayer clip_player;
    std::size_t last_index = 0;

public:
    DancingJunimoView(double nx, double ny, const SDL_Color& tint, int tier, JunimoState dance,
                      double appear_ms, bool mirrored);

    double depth() const;

    void draw(const RenderInfo& ctx, const UiBox& screen, double scene_ms);
};
