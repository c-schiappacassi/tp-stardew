#include "ore_hit_sound.h"

OreHitSound::OreHitSound(SoundEmitter& sfx): sfx(sfx) {}

void OreHitSound::on_damage(const HealthChange& change) {
    if (change.current > 0)
        sfx.cue(SoundId::OreHit, change.pos);
}

void OreHitSound::on_death(const HealthChange& change) { sfx.cue(SoundId::OreBreak, change.pos); }
