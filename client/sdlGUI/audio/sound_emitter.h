#pragma once

#include <cmath>
#include <vector>

#include "sdlGUI/render_info.h"
#include "sdlGUI/utils.h"

#include "audio.h"
#include "position.h"

class SoundEmitter {
private:
    static constexpr float FULL_VOLUME_RADIUS = 3.0f * TILE_TO_PIXEL;
    static constexpr float AUDIBLE_RADIUS = 22.0f * TILE_TO_PIXEL;

    struct Cue {
        SoundId id;
        Position pos;
    };

    std::vector<Cue> cues;

    static float distance_gain(const Position& ear, const Position& source);

public:
    SoundEmitter() = default;
    SoundEmitter(const SoundEmitter&) = delete;
    SoundEmitter& operator=(const SoundEmitter&) = delete;

    void cue(SoundId id, const Position& pos);
    void clear();
    void flush(const RenderInfo& ctx);
};
