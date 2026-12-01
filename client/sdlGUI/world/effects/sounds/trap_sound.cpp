#include "trap_sound.h"

TrapSound::TrapSound(SoundEmitter& sfx): sfx(sfx) {}

void TrapSound::on_activated(const TrapActivation& activation) {
    sfx.cue(activation.type == TrapType::WallFlame ? SoundId::TrapFlame : SoundId::TrapSpikes,
            activation.pos);
}
