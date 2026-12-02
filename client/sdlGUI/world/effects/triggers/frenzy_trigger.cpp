#include "frenzy_trigger.h"

void FrenzyTrigger::observe(bool frenzied, EnemyType type, const Position& pos) {
    if (!edge.update(frenzied))
        return;
    const FrenzyStart start{type, pos};
    notify([&](FrenzyListener& l) { l.on_frenzy(start); });
}
