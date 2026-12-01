#include "sound_emitter.h"

float SoundEmitter::distance_gain(const Position& ear, const Position& source) {
    const float dx = static_cast<float>(source.getX() - ear.getX());
    const float dy = static_cast<float>(source.getY() - ear.getY());
    const float distance = std::sqrt(dx * dx + dy * dy);
    if (distance <= FULL_VOLUME_RADIUS)
        return 1.0f;
    if (distance >= AUDIBLE_RADIUS)
        return 0.0f;
    return 1.0f - (distance - FULL_VOLUME_RADIUS) / (AUDIBLE_RADIUS - FULL_VOLUME_RADIUS);
}

void SoundEmitter::cue(SoundId id, const Position& pos) { cues.push_back(Cue{id, pos}); }

void SoundEmitter::clear() { cues.clear(); }

void SoundEmitter::flush(const RenderInfo& ctx) {
    if (cues.empty())
        return;
    if (ctx.audio.enabled()) {
        const Position& ear = ctx.state.get_local().pos;
        for (const Cue& c: cues) {
            const float gain = distance_gain(ear, c.pos);
            if (gain > 0.0f)
                ctx.audio.play(ctx.assets.get_sound(c.id), gain);
        }
    }
    cues.clear();
}
