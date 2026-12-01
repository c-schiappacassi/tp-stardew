#pragma once

#include <cstdint>
#include <map>
#include <optional>

#include "dtos/map_dtos.h"
#include "dungeon/dungeon_types.h"
#include "farm/farm_types.h"
#include "town/town_types.h"

#include "game_time.h"
#include "position.h"
#include "protocol_types.h"

struct WorldSetup {
    uint8_t worldId = 0;
    std::map<uint8_t, DungeonRoomLayout> layout;
    std::optional<DungeonEntrance> entrance;
    FarmLayout farm;
    TownConfig townConfig;
};

struct PreparedWorld {
    WorldSetup setup;
    ConstMapData visuals;
};
