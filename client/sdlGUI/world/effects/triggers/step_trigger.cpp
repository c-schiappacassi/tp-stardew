#include "step_trigger.h"

void StepTrigger::observe(PlayerState state, const Position& pos, Zone zone) {
    if (state != PlayerState::Walking) {
        next_step.reset();
        return;
    }
    const auto now = Clock::now();
    if (next_step && now < *next_step)
        return;

    next_step = now + INTERVAL;
    const Step step{pos, zone};
    notify([&](StepListener& l) { l.on_step(step); });
}
