#pragma once

#include <algorithm>
#include <cstddef>
#include <cmath>
#include <optional>
#include <stdexcept>
#include "render_info.h"
#include "utils.h"

#include "constants.h"

class Animator {
private:
    float elapsed_ms = 0.0f;
    bool finished = false;

    std::size_t current_frame_index(const Clip& clip);

public:
    void reset();

    void update(float delta_ms);

    std::size_t get_current_frame_index(const Clip& clip);

    bool is_finished() const;

    const AnimatedFrame& get_current_frame(const Clip& clip);
};
