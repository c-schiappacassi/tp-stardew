#pragma once

#include "../../../audio/sound_emitter.h"
#include "../listeners/health_listener.h"

class PlayerHurtSound: public HealthListener {
    SoundEmitter& sfx;

public:
    explicit PlayerHurtSound(SoundEmitter& sfx);

    void on_damage(const HealthChange& change) override;
};
