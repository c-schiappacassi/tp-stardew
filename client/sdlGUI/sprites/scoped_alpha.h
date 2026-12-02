#pragma once

#include <cstdint>
#include <optional>
#include <vector>

#include <SDL2/SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "position.h"
#include "sdlGUI/utils.h"

class ScopedAlpha {
private:
    SDL2pp::Texture& texture;
    bool active;

public:
    ScopedAlpha(SDL2pp::Texture& t, const std::optional<Uint8>& alpha);
    ~ScopedAlpha();
    ScopedAlpha(const ScopedAlpha&) = delete;
    ScopedAlpha& operator=(const ScopedAlpha&) = delete;
};