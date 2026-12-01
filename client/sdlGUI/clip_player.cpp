#include "clip_player.h"

#include "constants.h"

const AnimatedFrame* ClipPlayer::frame(const RenderInfo& ctx, const ClipId& id) {
    if (!current_clip || !(*current_clip == id)) {
        current_clip = id;
        anim.reset();
    }
    if (last_it >= 0 && ctx.it > last_it) {
        anim.update(static_cast<float>(ctx.it - last_it) * TICK_MS);
    }
    last_it = ctx.it;

    if (!ctx.assets.has_clip(id)) {
        return nullptr;
    }
    const Clip& clip = ctx.assets.get_clip(id);
    if (clip.sequence.empty()) {
        return nullptr;
    }
    index = anim.get_current_frame_index(clip);
    return &clip.sequence[index].frame;
}

const AnimatedFrame* ClipPlayer::draw_at(const RenderInfo& ctx, const ClipId& id,
                                         const Position& pos, const DrawOpts& opts) {
    const AnimatedFrame* f = frame(ctx, id);
    if (f)
        f->draw_at(ctx, pos, opts);
    return f;
}

std::size_t ClipPlayer::frame_index() const { return index; }

void ClipPlayer::reset() { current_clip.reset(); }
