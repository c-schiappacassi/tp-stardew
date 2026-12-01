#include "tilled_sound.h"

TilledSound::TilledSound(SoundEmitter& sfx): sfx(sfx) {}

void TilledSound::on_tilled(const SoilChange& change) { sfx.cue(SoundId::SoilTilled, change.pos); }
