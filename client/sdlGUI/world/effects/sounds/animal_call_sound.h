#pragma once
#include "../../../audio/sound_emitter.h"
#include "../listeners/animal_call_listener.h"
#include "../triggers/animal_call_trigger.h"


class AnimalCallSound: public AnimalCallListener {
    SoundEmitter& sfx;

public:
    explicit AnimalCallSound(SoundEmitter& sfx);

    void on_call(const AnimalCall& call) override;
};
