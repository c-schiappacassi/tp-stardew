#include "footstep_sound.h"

SoundId FootstepSound::sound_for(Zone zone) {
    switch (zone) {
        case Zone::Dungeon:
            return SoundId::StepStone;
        case Zone::InsideHouse:
            return SoundId::StepWood;
        default:
            return SoundId::StepGrass;  // Farm y Town
    }
}

FootstepSound::FootstepSound(SoundEmitter& sfx): sfx(sfx) {}

void FootstepSound::on_step(const Step& step) { sfx.cue(sound_for(step.zone), step.pos); }
