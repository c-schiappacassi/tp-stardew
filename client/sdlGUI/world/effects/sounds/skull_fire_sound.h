#pragma once

#include "../../../audio/sound_emitter.h"
#include "../listeners/attack_listener.h"

#include "protocol_types.h"

class SkullFireSound: public AttackListener {
    SoundEmitter& sfx;

public:
    explicit SkullFireSound(SoundEmitter& sfx);

    void on_attack(const AttackStart& start) override;
};
