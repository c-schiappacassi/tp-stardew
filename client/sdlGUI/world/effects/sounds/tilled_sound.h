#pragma once

#include "../../../audio/sound_emitter.h"
#include "../listeners/soil_listener.h"

class TilledSound: public SoilListener {
    SoundEmitter& sfx;

public:
    explicit TilledSound(SoundEmitter& sfx);

    void on_tilled(const SoilChange& change) override;
};
