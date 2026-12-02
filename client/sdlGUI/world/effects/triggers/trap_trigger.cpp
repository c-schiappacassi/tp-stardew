#include "trap_trigger.h"

void TrapTrigger::observe(TrapState state, TrapType type, const Position& pos) {
    if (!edge.update(state == TrapState::Active))
        return;
    const TrapActivation activation{type, pos};
    notify([&](TrapListener& l) { l.on_activated(activation); });
}
