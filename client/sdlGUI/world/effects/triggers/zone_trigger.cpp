#include "zone_trigger.h"

void ZoneTrigger::observe(Zone zone) {
    if (last && *last == zone)
        return;
    const ZoneChange change{last, zone};
    last = zone;
    notify([&](ZoneListener& l) { l.on_enter(change); });
}
