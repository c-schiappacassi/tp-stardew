#pragma once

#include <cstdint>
#include <optional>
#include <vector>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "position.h"
#include "sdlGUI/utils.h"

struct RenderInfo;

class ScopedTint {
private:
    SDL2pp::Texture& texture;
    bool active;

public:
    ScopedTint(SDL2pp::Texture& t, const std::optional<SDL_Color>& tint);
    ~ScopedTint();
    ScopedTint(const ScopedTint&) = delete;
    ScopedTint& operator=(const ScopedTint&) = delete;
};