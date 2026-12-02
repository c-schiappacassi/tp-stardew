#include "world/world_types.h"

void InteriorTemplate::applyTo(InteriorLayout& room) const {
    room.terrain = terrain;
    room.entry = entry;
    room.exit = exit;
    room.beds = beds;
    room.background = background;
}
