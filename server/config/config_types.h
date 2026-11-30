#pragma once

#include "commerce/commerce_types.h"
#include "community/community_types.h"
#include "dungeon/dungeon_types.h"
#include "farm/farm_config.h"
#include "player/player_types.h"
#include "world/world_types.h"

struct GameConfig {
    DungeonConfig dungeon;
    PlayerConfig player;
    FarmConfig farm{};
    MarketConfig market;
    InteriorTemplates interiors;
    CommunityConfig community;
};
