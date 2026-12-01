#include "skull_fire_sound.h"

SkullFireSound::SkullFireSound(SoundEmitter& sfx): sfx(sfx) {}

void SkullFireSound::on_attack(const AttackStart& start) {
    if (start.type == EnemyType::Skull)
        sfx.cue(SoundId::SkullFire, start.pos);
}
