#include "chest_sound.h"

ChestSound::ChestSound(SoundEmitter& sfx): sfx(sfx) {}

void ChestSound::on_opened(const ChestOpening& chest) { sfx.cue(SoundId::ChestOpen, chest.pos); }

void ChestSound::on_closed(const ChestOpening& chest) { sfx.cue(SoundId::ChestClose, chest.pos); }
