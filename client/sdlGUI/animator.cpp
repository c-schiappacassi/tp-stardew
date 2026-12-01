#include "animator.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <stdexcept>

std::size_t Animator::current_frame_index(const Clip& clip) {
    if (clip.sequence.empty()) {
        return 0;
    }

    float elapsed = elapsed_ms;

    for (std::size_t i = 0; i < clip.sequence.size(); ++i) {
        const float duration = static_cast<float>(std::max(1, clip.sequence[i].duration_ms));

        if (elapsed < duration) {
            return i;
        }

        elapsed -= duration;
    }

    if (clip.loop) {
        const float total_duration = std::accumulate(
                clip.sequence.begin(), clip.sequence.end(), 0.0f,
                [](float total, const ClipFrame& frame) {
                    return total + static_cast<float>(std::max(1, frame.duration_ms));
                });

        if (total_duration > 0.0f) {
            elapsed_ms = std::fmod(elapsed_ms, total_duration);
        }

        return current_frame_index(clip);
    }

    finished = true;
    return clip.sequence.size() - 1;
}

void Animator::reset() {
    elapsed_ms = 0.0f;
    finished = false;
}

void Animator::update(float delta_ms) {
    if (!finished && delta_ms > 0.0f) {
        elapsed_ms += delta_ms;
    }
}

std::size_t Animator::get_current_frame_index(const Clip& clip) {
    return current_frame_index(clip);
}

bool Animator::is_finished() const { return finished; }

const AnimatedFrame& Animator::get_current_frame(const Clip& clip) {
    if (clip.sequence.empty()) {
        throw std::runtime_error("Animator: clip sin frames");
    }

    const std::size_t index = current_frame_index(clip);
    return clip.sequence[index].frame;
}
