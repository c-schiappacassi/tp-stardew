#include "player_hurt_sound.h"

PlayerHurtSound::PlayerHurtSound(SoundEmitter& sfx): sfx(sfx) {}

void PlayerHurtSound::on_damage(const HealthChange& change) {
    sfx.cue(SoundId::PlayerHurt, change.pos);
}
