#pragma once

#include "../listeners/health_listener.h"

#include "tint_emitter.h"

class HitFlash: public HealthListener {
    TintEmitter& vfx;

public:
    explicit HitFlash(TintEmitter& vfx);

    void on_damage(const HealthChange& change) override;
};
