#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <optional>
#include <stdexcept>

#include "animator.h"
#include "constants.h"
#include "render_info.h"
#include "sprites/sprite.h"
#include "utils.h"

class ClipPlayer {
private:
    Animator anim;
    std::optional<ClipId> current_clip;
    int64_t last_it = -1;
    std::size_t index = 0;

public:
    const AnimatedFrame* frame(const RenderInfo& ctx, const ClipId& id);

    const AnimatedFrame* draw_at(const RenderInfo& ctx, const ClipId& id, const Position& pos,
                                 const DrawOpts& opts = {});

    std::size_t frame_index() const;

    void reset();
};
