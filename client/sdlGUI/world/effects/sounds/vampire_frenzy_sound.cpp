#include "vampire_frenzy_sound.h"

VampireFrenzySound::VampireFrenzySound(SoundEmitter& sfx): sfx(sfx) {}

void VampireFrenzySound::on_frenzy(const FrenzyStart& start) {
    if (start.type == EnemyType::VampireMale || start.type == EnemyType::VampireFemale) {
        sfx.cue(SoundId::VampireFrenzy, start.pos);
    }
}
