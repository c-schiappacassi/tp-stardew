#pragma once

#include "commerce/commerce_types.h"
#include "community/community_types.h"
#include "dungeon/dungeon_types.h"
#include "farm/farm_config.h"
#include "player/player_types.h"
#include "player/time/day_cycle.h"
#include "world/interactions/world_interactions.h"
#include "world/world_types.h"

struct GameConfig {
    DungeonConfig dungeon;
    PlayerConfig player;
    DayConfig day;
    WorldInteractionConfig worldInteractions;
    FarmConfig farm;
    MarketConfig market;
    InteriorTemplates interiors;
    CommunityConfig community;
};
