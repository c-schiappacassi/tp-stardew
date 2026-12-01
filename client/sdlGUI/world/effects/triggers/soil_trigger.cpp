#include "soil_trigger.h"

void SoilTrigger::observe(const std::vector<Position>& tilled) {
    bool changed = !primed || tilled.size() != known.size();

    for (const Position& p: tilled) {
        if (known.count({p.getX(), p.getY()}) != 0)
            continue;
        changed = true;
        if (primed) {
            const SoilChange change{p};
            notify([&](SoilListener& l) { l.on_tilled(change); });
        }
    }

    if (!changed)
        return;
    known.clear();
    for (const Position& p: tilled) known.insert({p.getX(), p.getY()});
    primed = true;
}
