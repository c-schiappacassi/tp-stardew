#include "scoped_tint.h"


ScopedTint::ScopedTint(SDL2pp::Texture& t, const std::optional<SDL_Color>& tint):
        texture(t), active(tint.has_value()) {
    if (active)
        texture.SetColorMod(tint->r, tint->g, tint->b);
}

ScopedTint::~ScopedTint() {
    if (active)
        texture.SetColorMod(255, 255, 255);
}