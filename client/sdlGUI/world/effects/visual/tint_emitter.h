#pragma once

#include <optional>

#include <SDL2/SDL.h>

#include "../../../render_info.h"

class TintEmitter {
private:
    static constexpr long long FLASH_TICKS = 12;
    static constexpr int FLASH_PEAK_GB = 70;

    bool pending = false;
    bool running = false;
    long long start_it = 0;

public:
    TintEmitter() = default;
    TintEmitter(const TintEmitter&) = delete;
    TintEmitter& operator=(const TintEmitter&) = delete;

    void flash();
    std::optional<SDL_Color> tint(const RenderInfo& ctx);
};

std::optional<SDL_Color> combine_tint(const std::optional<SDL_Color>& a,
                                      const std::optional<SDL_Color>& b);
