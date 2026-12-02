#include "animal_call_trigger.h"

AnimalCallTrigger::Clock::time_point AnimalCallTrigger::schedule(AnimalType type) {
    const Gap gap = is_cow(type) ? COW_GAP : CHICKEN_GAP;
    const int seconds = std::uniform_int_distribution<int>(gap.min_seconds, gap.max_seconds)(rng);
    return Clock::now() + std::chrono::seconds(seconds);
}

bool AnimalCallTrigger::is_cow(AnimalType t) {
    return t == AnimalType::BrownCow || t == AnimalType::WhiteCow;
}

void AnimalCallTrigger::observe(AnimalType type, const Position& pos) {
    if (!next_call) {
        next_call = schedule(type);
        return;
    }
    if (Clock::now() < *next_call)
        return;

    next_call = schedule(type);
    const AnimalCall call{type, pos};
    notify([&](AnimalCallListener& l) { l.on_call(call); });
}
