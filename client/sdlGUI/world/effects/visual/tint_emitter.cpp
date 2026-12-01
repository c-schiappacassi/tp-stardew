#include "tint_emitter.h"

void TintEmitter::flash() { pending = true; }

std::optional<SDL_Color> TintEmitter::tint(const RenderInfo& ctx) {
    if (pending) {
        pending = false;
        running = true;
        start_it = ctx.it;
    }
    if (!running)
        return std::nullopt;

    const long long elapsed = ctx.it - start_it;
    if (elapsed >= FLASH_TICKS) {
        running = false;
        return std::nullopt;
    }

    const float t = static_cast<float>(elapsed) / static_cast<float>(FLASH_TICKS);
    const Uint8 gb = static_cast<Uint8>(FLASH_PEAK_GB + (255 - FLASH_PEAK_GB) * t);
    return SDL_Color{255, gb, gb, 255};
}

std::optional<SDL_Color> combine_tint(const std::optional<SDL_Color>& a,
                                      const std::optional<SDL_Color>& b) {
    if (!a)
        return b;
    if (!b)
        return a;
    return SDL_Color{static_cast<Uint8>(a->r * b->r / 255), static_cast<Uint8>(a->g * b->g / 255),
                     static_cast<Uint8>(a->b * b->b / 255), 255};
}
