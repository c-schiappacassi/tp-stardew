#include "sprite.h"

#include "render_info.h"

// ---------- ScopedTint ----------

ScopedTint::ScopedTint(SDL2pp::Texture& t, const std::optional<SDL_Color>& tint):
        texture(t), active(tint.has_value()) {
    if (active)
        texture.SetColorMod(tint->r, tint->g, tint->b);
}

ScopedTint::~ScopedTint() {
    if (active)
        texture.SetColorMod(255, 255, 255);
}

// ---------- ScopedAlpha ----------

ScopedAlpha::ScopedAlpha(SDL2pp::Texture& t, const std::optional<Uint8>& alpha):
        texture(t), active(alpha.has_value()) {
    if (active)
        texture.SetBlendMode(SDL_BLENDMODE_BLEND).SetAlphaMod(*alpha);
}

ScopedAlpha::~ScopedAlpha() {
    if (active)
        texture.SetAlphaMod(255);
}

// ---------- Sprite ----------

Sprite Sprite::from(SpriteId id, const SDL2pp::Rect& r, int anchor_dx, int anchor_dy) {
    return Sprite(id, static_cast<uint16_t>(r.x), static_cast<uint16_t>(r.y),
                  static_cast<uint16_t>(r.w), static_cast<uint16_t>(r.h),
                  static_cast<int16_t>(anchor_dx), static_cast<int16_t>(anchor_dy));
}

SpriteId Sprite::get_sprite_id() const { return sprite_id; }

int Sprite::get_width() const { return width; }

int Sprite::get_height() const { return height; }

int Sprite::get_dx(bool flip) const { return flip ? -(dx + static_cast<int>(width)) : dx; }

int Sprite::get_dy() const { return dy; }

SDL2pp::Rect Sprite::src() const { return SDL2pp::Rect(x, y, width, height); }

SDL2pp::Rect Sprite::rect_at(int px, int py, int scale) const {
    return SDL2pp::Rect(px, py, width * scale, height * scale);
}

void Sprite::blit(const RenderInfo& ctx, const SDL2pp::Rect& dst, const DrawOpts& opts) const {
    SDL2pp::Texture& texture = ctx.assets.get_texture(sprite_id);
    ScopedTint scoped_tint(texture, opts.tint);
    ScopedAlpha scoped_alpha(texture, opts.alpha);

    SDL2pp::Optional<SDL2pp::Point> center = SDL2pp::NullOpt;
    if (opts.angle != 0.0) {
        const int z = dst.w / width;
        const int px = opts.flip ? width - opts.pivot.x : opts.pivot.x;
        center = SDL2pp::Point(px * z, opts.pivot.y * z);
    }
    ctx.r.Copy(texture, src(), dst, opts.flip ? -opts.angle : opts.angle, center,
               opts.flip ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
}

void Sprite::draw(const RenderInfo& ctx, const SDL2pp::Point& origin, const DrawOpts& opts) const {
    const int z = opts.scale.value_or(ctx.cam.get_zoom());
    blit(ctx,
         SDL2pp::Rect(origin.x + get_dx(opts.flip) * z, origin.y + dy * z, width * z, height * z),
         opts);
}

void Sprite::draw_at(const RenderInfo& ctx, const Position& world, const DrawOpts& opts) const {
    draw(ctx, ctx.cam.world_to_screen(world.getX(), world.getY() + opts.world_dy), opts);
}

void Sprite::draw_box(const RenderInfo& ctx, const SDL2pp::Rect& dst, int corner, int scale) const {
    const int c = corner * scale;
    const int sx[4] = {0, corner, width - corner, width};
    const int sy[4] = {0, corner, height - corner, height};
    const int ox[4] = {0, c, dst.w - c, dst.w};
    const int oy[4] = {0, c, dst.h - c, dst.h};

    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) {
            const SDL2pp::Rect piece(x + sx[col], y + sy[row], sx[col + 1] - sx[col],
                                     sy[row + 1] - sy[row]);
            const SDL2pp::Rect out(dst.x + ox[col], dst.y + oy[row], ox[col + 1] - ox[col],
                                   oy[row + 1] - oy[row]);
            from(sprite_id, piece).blit(ctx, out);
        }
    }
}

// ---------- FlippableSprite ----------

const Sprite& FlippableSprite::get_sprite() const { return sprite; }

bool FlippableSprite::is_flipped() const { return flip; }

void FlippableSprite::draw_at(const RenderInfo& ctx, const Position& world, DrawOpts opts) const {
    opts.flip = flip;
    sprite.draw_at(ctx, world, opts);
}

// ---------- ToolFrame ----------

void ToolFrame::draw(const RenderInfo& ctx, const SDL2pp::Point& anchor, bool flip) const {
    sprite.draw(ctx, anchor, {.flip = flip, .angle = angle, .pivot = pivot});
}

// ---------- AnimatedFrame ----------

AnimatedFrame::AnimatedFrame(const Sprite& s, bool flipped, const LayerOffsets& layer_offsets):
        sprite(s), flip(flipped), offsets(layer_offsets) {}

const Sprite& AnimatedFrame::get_sprite() const { return sprite; }

bool AnimatedFrame::is_flipped() const { return flip; }

const LayerOffsets& AnimatedFrame::get_offsets() const { return offsets; }

void AnimatedFrame::draw_at(const RenderInfo& ctx, const Position& world, DrawOpts opts) const {
    opts.flip = flip;
    sprite.draw_at(ctx, world, opts);
}
