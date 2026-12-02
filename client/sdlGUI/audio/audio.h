#pragma once

#include <random>

#include "sdlGUI/utils.h"

namespace audio_volumes {
static constexpr int MAX_LEVEL = 10;
static constexpr int DEFAULT_LEVEL = 8;
}  // namespace audio_volumes

class Audio {
private:
    bool ready = false;
    int music = audio_volumes::DEFAULT_LEVEL;
    int sfx = audio_volumes::DEFAULT_LEVEL;
    int ambience_channel = -1;
    float ambience_gain = 1.0f;

    static int free_channel();
    static float level_gain(int level);

public:
    Audio();
    ~Audio();

    Audio(const Audio&) = delete;
    Audio& operator=(const Audio&) = delete;

    bool enabled() const;

    int music_level() const;
    int sfx_level() const;
    void set_music_level(int level);
    void set_sfx_level(int level);

    void play(const Sound& sound, float volume = 1.0f);

    void play_ambience(const Sound& sound, int fade_ms);
};
