#pragma once

#include "../listeners/health_listener.h"
#include "../../../audio/sound_emitter.h"

#include "protocol_types.h"

class EnemyHurtSound : public HealthListener {
    SoundEmitter& sfx;
    SoundId sound;

    static SoundId sound_for(EnemyType type);

public:
    EnemyHurtSound(SoundEmitter& sfx, EnemyType type);

    void on_damage(const HealthChange& change) override;
};
