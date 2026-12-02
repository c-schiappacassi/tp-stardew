#include "scoped_alpha.h"

ScopedAlpha::ScopedAlpha(SDL2pp::Texture& t, const std::optional<Uint8>& alpha):
        texture(t), active(alpha.has_value()) {
    if (active)
        texture.SetBlendMode(SDL_BLENDMODE_BLEND).SetAlphaMod(*alpha);
}

ScopedAlpha::~ScopedAlpha() {
    if (active)
        texture.SetAlphaMod(255);
}