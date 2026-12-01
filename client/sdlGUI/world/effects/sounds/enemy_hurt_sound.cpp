#include "enemy_hurt_sound.h"

SoundId EnemyHurtSound::sound_for(EnemyType type) {
    switch (type) {
        case EnemyType::Skeleton:
            return SoundId::EnemyHurtSkeleton;
        case EnemyType::Orc:
            return SoundId::EnemyHurtGolem;
        case EnemyType::VampireMale:
        case EnemyType::VampireFemale:
            return SoundId::EnemyHurtVampire;
        default:
            return SoundId::EnemyHurtGeneric;
    }
}

EnemyHurtSound::EnemyHurtSound(SoundEmitter& sfx, EnemyType type):
        sfx(sfx), sound(sound_for(type)) {}

void EnemyHurtSound::on_damage(const HealthChange& change) { sfx.cue(sound, change.pos); }
