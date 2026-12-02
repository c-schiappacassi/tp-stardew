#include "watered_sound.h"

WateredSound::WateredSound(SoundEmitter& sfx): sfx(sfx) {}

void WateredSound::on_watered(const CropWatering& watering) {
    sfx.cue(SoundId::PlantWatered, watering.pos);
}
