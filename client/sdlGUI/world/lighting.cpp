#include "lighting.h"

SDL_BlendMode LightMap::additive_blend() {
    static const SDL_BlendMode mode = SDL_ComposeCustomBlendMode(
            SDL_BLENDFACTOR_ONE, SDL_BLENDFACTOR_ONE, SDL_BLENDOPERATION_ADD, SDL_BLENDFACTOR_ONE,
            SDL_BLENDFACTOR_ONE, SDL_BLENDOPERATION_ADD);
    return mode;
}

void LightMap::ensure_target(SDL2pp::Renderer& r, const SDL2pp::Point& size) {
    if (target && target_size == size)
        return;
    target.emplace(r, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, size.x, size.y);
    target->SetBlendMode(SDL_BLENDMODE_MOD);
    target_size = size;
}

Uint8 LightMap::scaled(Uint8 channel, double k) {
    return static_cast<Uint8>(std::clamp(channel * k, 0.0, 255.0) + 0.5);
}

void LightMap::draw(const RenderInfo& ctx, const SDL_Color& ambient,
                    const std::vector<lighting::Light>& lights) {
    if (lighting::is_white(ambient))
        return;

    const SDL2pp::Point screen = ctx.r.GetOutputSize();
    ensure_target(ctx.r, screen);

    ctx.r.SetTarget(*target);
    ctx.r.SetDrawBlendMode(SDL_BLENDMODE_NONE);
    ctx.r.SetDrawColor(ambient.r, ambient.g, ambient.b, 255);
    ctx.r.Clear();

    SDL2pp::Texture& glow = ctx.assets.get_texture(SpriteId::LightGlow);
    glow.SetBlendMode(additive_blend());
    for (const lighting::Light& l: lights) {
        ScopedTint tint(glow,
                        SDL_Color{scaled(l.color.r, l.intensity), scaled(l.color.g, l.intensity),
                                  scaled(l.color.b, l.intensity), 255});
        ctx.r.Copy(glow, SDL2pp::NullOpt, rect_centered_on(l.center, 2 * l.radius, 2 * l.radius));
    }

    ctx.r.SetTarget();
    ctx.r.Copy(*target);
}
