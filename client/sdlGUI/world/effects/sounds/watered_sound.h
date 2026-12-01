#pragma once

#include "../../../audio/sound_emitter.h"
#include "../listeners/crop_listener.h"

class WateredSound: public CropListener {
    SoundEmitter& sfx;

public:
    explicit WateredSound(SoundEmitter& sfx);

    void on_watered(const CropWatering& watering) override;
};
