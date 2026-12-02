#include "chest_trigger.h"

void ChestTrigger::observe(bool open, const Position& pos) {
    const ChestOpening event{pos};
    if (opening.update(open))
        notify([&](ChestListener& l) { l.on_opened(event); });
    if (closing.update(!open))
        notify([&](ChestListener& l) { l.on_closed(event); });
}
