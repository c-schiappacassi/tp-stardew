#pragma once

#include "../listeners/health_listener.h"
#include "../../../audio/sound_emitter.h"

class OreHitSound : public HealthListener {
    SoundEmitter& sfx;

public:
    explicit OreHitSound(SoundEmitter& sfx);

    void on_damage(const HealthChange& change) override;
    void on_death(const HealthChange& change) override;
};
