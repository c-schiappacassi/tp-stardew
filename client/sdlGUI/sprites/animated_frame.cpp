#include "animated_frame.h"

AnimatedFrame::AnimatedFrame(const Sprite& s, bool flipped, const LayerOffsets& layer_offsets):
        sprite(s), flip(flipped), offsets(layer_offsets) {}

const Sprite& AnimatedFrame::get_sprite() const { return sprite; }

bool AnimatedFrame::is_flipped() const { return flip; }

const LayerOffsets& AnimatedFrame::get_offsets() const { return offsets; }

void AnimatedFrame::draw_at(const RenderInfo& ctx, const Position& world, DrawOpts opts) const {
    opts.flip = flip;
    sprite.draw_at(ctx, world, opts);
}
