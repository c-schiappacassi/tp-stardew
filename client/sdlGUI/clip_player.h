#pragma once

#include <algorithm>
#include <cstddef>
#include <cmath>
#include <optional>
#include <stdexcept>
#include "render_info.h"
#include "animator.h"
#include "utils.h"
#include "sprite.h"

#include "constants.h"

class ClipPlayer {
private:
    Animator anim;
    std::optional<ClipId> current_clip;
    long long last_it = -1;
    std::size_t index = 0;

public:
    const AnimatedFrame* frame(const RenderInfo& ctx, const ClipId& id);

    const AnimatedFrame* draw_at(const RenderInfo& ctx, const ClipId& id, const Position& pos, const DrawOpts& opts = {});

    std::size_t frame_index() const;

    void reset();
};
