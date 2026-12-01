#pragma once

#include <cstdint>
#include <optional>

#include "trigger.h"
#include "../listeners/health_listener.h"
#include "position.h"

class HealthTrigger : public Trigger<HealthListener> {
    std::optional<uint16_t> last_health;

public:
    void observe(uint16_t health, const Position& pos);
};
