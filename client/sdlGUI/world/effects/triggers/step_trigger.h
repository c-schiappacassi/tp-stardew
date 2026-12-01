#pragma once

#include <chrono>
#include <optional>

#include "../listeners/step_listener.h"

#include "position.h"
#include "protocol_types.h"
#include "trigger.h"

class StepTrigger: public Trigger<StepListener> {
    using Clock = std::chrono::steady_clock;
    static constexpr std::chrono::milliseconds INTERVAL{400};

    std::optional<Clock::time_point> next_step;

public:
    void observe(PlayerState state, const Position& pos, Zone zone);
};
