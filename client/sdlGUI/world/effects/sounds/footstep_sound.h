#pragma once

#include "../listeners/step_listener.h"
#include "../../../audio/sound_emitter.h"

#include "protocol_types.h"

class FootstepSound : public StepListener {
    SoundEmitter& sfx;

    static SoundId sound_for(Zone zone);

public:
    explicit FootstepSound(SoundEmitter& sfx);

    void on_step(const Step& step) override;
};
