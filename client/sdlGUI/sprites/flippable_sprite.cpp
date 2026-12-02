#include "flippable_sprite.h"

const Sprite& FlippableSprite::get_sprite() const { return sprite; }

bool FlippableSprite::is_flipped() const { return flip; }

void FlippableSprite::draw_at(const RenderInfo& ctx, const Position& world, DrawOpts opts) const {
    opts.flip = flip;
    sprite.draw_at(ctx, world, opts);
}