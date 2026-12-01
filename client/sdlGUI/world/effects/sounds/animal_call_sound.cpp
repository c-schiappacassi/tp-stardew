#include "animal_call_sound.h"

AnimalCallSound::AnimalCallSound(SoundEmitter& sfx): sfx(sfx) {}

void AnimalCallSound::on_call(const AnimalCall& call) {
    sfx.cue(AnimalCallTrigger::is_cow(call.type) ? SoundId::CowMoo : SoundId::ChickenCall,
            call.pos);
}
