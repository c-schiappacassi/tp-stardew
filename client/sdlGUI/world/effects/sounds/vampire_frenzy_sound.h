#pragma once

#include "../../../audio/sound_emitter.h"
#include "../listeners/frenzy_listener.h"

#include "protocol_types.h"

class VampireFrenzySound: public FrenzyListener {
    SoundEmitter& sfx;

public:
    explicit VampireFrenzySound(SoundEmitter& sfx);

    void on_frenzy(const FrenzyStart& start) override;
};
