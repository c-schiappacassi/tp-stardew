#pragma once

#include <chrono>
#include <optional>
#include <random>

#include "../listeners/animal_call_listener.h"

#include "position.h"
#include "protocol_types.h"
#include "trigger.h"

class AnimalCallTrigger: public Trigger<AnimalCallListener> {
    using Clock = std::chrono::steady_clock;

    struct Gap {
        int min_seconds;
        int max_seconds;
    };

    static constexpr Gap COW_GAP{25, 70};
    static constexpr Gap CHICKEN_GAP{15, 45};

    std::mt19937 rng{std::random_device{}()};
    std::optional<Clock::time_point> next_call;

    Clock::time_point schedule(AnimalType type);

public:
    static bool is_cow(AnimalType t);

    void observe(AnimalType type, const Position& pos);
};
